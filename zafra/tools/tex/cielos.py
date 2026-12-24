"""Cielos de ZAFRA: panoramas de 1024x256 que cierran a los lados.

  python3 tools/tex/cielos.py               arma los cuatro
  python3 tools/tex/cielos.py CIELO_LUNA    arma uno (build/pics/NOMBRE.npz y build/hojas/pic_NOMBRE.png)

Fila 0 = lo mas alto (52 grados), fila 213 = horizonte. El motor estira la fila 0 hasta el cenit y la 255 hacia abajo: esas puntas van lisas.
Con la vista recta se ven las filas 115 a 213: ahi esta lo importante de cada cielo.
Los cerros salen de un terreno 3D visto en 360 grados; las nubes y el humo alto, de un plano en altura con su perspectiva.
Todo se pinta en OKLab y se pasa a la paleta con trama ordenada entre pares de colores vecinos.
"""
import os, sys
import numpy as np
from PIL import Image, ImageDraw
AQUI = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(AQUI, ".."))
import palette as P

W, H, HOR = 1024, 256, 213; ESC = W / (2 * np.pi)            # pixeles por radian (y por unidad de pendiente)
FX, FY = np.meshgrid(np.arange(W) + 0.5, np.arange(H) + 0.5); ALT = HOR - FY    # ALT = pixeles sobre el horizonte
IDX = {n: i * 16 for i, (n, _) in enumerate(P.RAMPS)}; LABR = {n: P.PAL_LAB[i * 16:i * 16 + 16] for i, (n, _) in enumerate(P.RAMPS)}
BAYER = np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]); TRAMA = (np.tile(BAYER, (H // 4, W // 4)) + 0.5) / 16

# ---------- utilidades ----------
def T(r, t): t = np.clip(np.asarray(t, float), 0, 15); i = np.minimum(t.astype(int), 14); f = (t - i)[..., None]; return LABR[r][i] * (1 - f) + LABR[r][i + 1] * f
def ix(r, t): return IDX[r] + np.clip(np.round(t), 0, 15).astype(int)
def paso(a, b, x): t = np.clip((x - a) / (b - a), 0, 1); return t * t * (3 - 2 * t)
def mez(a, b, k): k = np.clip(np.asarray(k, float), 0, 1); return a + (b - a) * (k[..., None] if k.ndim == 2 else k)
def lejos(x, c): return (x - c + W / 2) % W - W / 2                 # diferencia de columnas con vuelta
def azar(s): return np.random.default_rng(s)
def ruido(s, x, y, per=None):
    """ruido de gradiente en (x, y); per = periodo entero en x"""
    r = azar(s); g = r.random((256, 256)) * 2 * np.pi; gx, gy = np.cos(g), np.sin(g); i, j = np.floor(x).astype(int), np.floor(y).astype(int); u, v = x - i, y - j; su, sv = u * u * u * (u * (u * 6 - 15) + 10), v * v * v * (v * (v * 6 - 15) + 10); w = (lambda k: k % per) if per else (lambda k: k & 255); i0, i1, j0, j1 = w(i) & 255, w(i + 1) & 255, j & 255, (j + 1) & 255
    a = (gx[j0, i0] * u + gy[j0, i0] * v); b = (gx[j0, i1] * (u - 1) + gy[j0, i1] * v); c = (gx[j1, i0] * u + gy[j1, i0] * (v - 1)); d = (gx[j1, i1] * (u - 1) + gy[j1, i1] * (v - 1)); p = a + (b - a) * su; q = c + (d - c) * su; return (p + (q - p) * sv) * 1.55
def fbm(s, x, y, oct=4, g=0.5, per=None):
    t = n = 0; a = 1.0
    for k in range(oct): t = t + a * ruido(s + k * 31, x * 2 ** k, y * 2 ** k, per * 2 ** k if per else None); n += a; a *= g
    return t / n * 1.25
def plano(alto=1.0, viento=(0, 0)):
    """punto de una capa horizontal a esa altura, para cada pixel del cielo"""
    r = alto * ESC / np.maximum(ALT, 1.5); az = FX / ESC; return r * np.cos(az) + viento[0], r * np.sin(az) + viento[1], r
def degrade(paradas, y=None):
    """color por fila: [(fila, color OKLab)]"""
    y = FY if y is None else y; ys = [p[0] for p in paradas]; cs = np.array([p[1] for p in paradas]); return np.stack([np.interp(y, ys, cs[:, k]) for k in range(3)], -1)

def trama(lab, rampas, brillo=False, castigo=0.10, sobre=None):
    """OKLab -> indices con trama de puntos 4x4 entre los dos colores que mejor mezclan"""
    ids = np.array([IDX[r] + i for r in rampas for i in range(16) if IDX[r] + i > 0]); q = P.PAL_LAB[ids]; o = np.argsort(q[:, 0]); ids, q = ids[o], q[o]; a, b = np.triu_indices(len(q)); A, D = q[a], q[b] - q[a]; pe = np.array([1.0, 2.0, 2.0]); dd = (D * D * pe).sum(1); ok = dd < 0.022; A, D, dd, a, b = A[ok], D[ok], dd[ok], a[ok], b[ok]; dn = np.maximum(dd, 1e-9)
    k = np.round(lab.reshape(-1, 3) * np.array([220, 260, 260])).astype(int); u, inv = np.unique(k, axis=0, return_inverse=True); c = u / np.array([220, 260, 260.0]); res = np.zeros((len(u), 3))
    for i in range(0, len(u), 1500):
        t = ((c[i:i + 1500, None] - A[None]) * D[None] * pe).sum(-1) / dn; t = np.clip(np.round(t * 16) / 16, 0, 1); e = ((A[None] + t[..., None] * D[None] - c[i:i + 1500, None]) ** 2 * pe).sum(-1) + castigo * dd * t * (1 - t); m = np.argmin(e, 1); res[i:i + 1500, 0] = ids[a[m]]; res[i:i + 1500, 1] = ids[b[m]]; res[i:i + 1500, 2] = t[np.arange(len(m)), m]
    r = res[inv.reshape(-1)]; n = lab.shape[0] * lab.shape[1]; th = TRAMA[:lab.shape[0], :lab.shape[1]].reshape(-1); return np.where(r[:, 2] > th[:n], r[:, 1], r[:, 0]).astype(np.uint8).reshape(lab.shape[:2])

class Capa:
    """dibujo con vuelta: lo que se sale por un lado entra por el otro. k = sobremuestreo (la mascara sale por umbral)"""
    PAD = 160
    def __init__(s, k=1): s.k = k; s.im = Image.new("L", ((W + 2 * s.PAD) * k, H * k)); s.d = ImageDraw.Draw(s.im)
    def _p(s, pts): return [((x + s.PAD) * s.k, y * s.k) for x, y in pts]
    def linea(s, pts, v=255, a=1): s.d.line(s._p(pts), fill=v, width=max(1, int(round(a * s.k))) if s.k > 1 else a)
    def poli(s, pts, v=255): s.d.polygon(s._p(pts), fill=v)
    def caja(s, x0, y0, x1, y1, v=255): (a, b), (c, d) = s._p([(x0, y0), (x1, y1)]); s.d.rectangle([a, b, c, d], fill=v)
    def elipse(s, x0, y0, x1, y1, v=255): (a, b), (c, d) = s._p([(x0, y0), (x1, y1)]); s.d.ellipse([a, b, c, d], fill=v)
    def ya(s, corte=0.40):
        a = np.array(s.im); p = s.PAD
        if s.k > 1: a = (a.reshape(H, s.k, W + 2 * p, s.k).mean((1, 3)) > corte * 255).astype(np.uint8) * 255
        r = a[:, p:p + W].copy(); r[:, -p:] = np.maximum(r[:, -p:], a[:, :p]); r[:, :p] = np.maximum(r[:, :p], a[:, p + W:]); return r

# ---------- estrellas ----------
def estrellas(s, n, denso=None, brillo=None):
    """lista (x, y, magnitud 0..1). denso(x, y) = probabilidad de quedar"""
    r = azar(s); out = []
    while len(out) < n:
        x, y, m = r.random() * W, 8 + r.random() * (HOR - 14), r.random()
        if denso is None or r.random() < denso(x, y): out.append((x, y, m ** 3.2))
    return out
CRUZ = [(0, 0, 0.98), (4.5, -16.5, 0.85), (9.0, -7.0, 0.95), (-3.5, -9.5, 0.70), (1.0, -5.5, 0.30), (33, 1.5, 1.0), (24, -1.5, 0.92)]    # Cruz del Sur y las dos que la senialan
def pon_estrellas(img, lista, libre):
    """libre: mascara 0..1 de cielo despejado"""
    for x, y, m in lista:
        i, j = int(x) % W, int(y)
        if not (6 <= j < HOR) or libre[j, i] < 0.5: continue
        img[j, i] = ix("noche", 6.5 + 8.5 * m) if (i * 7 + j * 3) % 5 else ix("hueso", 8 + 7 * m)
        if m > 0.55: img[j, i] = ix("hueso", 15)
        if m > 0.80:
            for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)): q = (j + b, (i + a) % W); img[q] = np.where(libre[q] > 0.5, ix("noche", 8 + 3 * m), img[q])

# ---------- terreno en 360 grados ----------
def panorama(alto, d0, d1, pasos=420, ss=2):
    """recorre el terreno alto(x, y) desde el centro. Devuelve distancia, normal y altura por pixel (nan = cielo), a ss por lado"""
    n = W * ss; az = (np.arange(n) + 0.5) / n * 2 * np.pi; ca, sa = np.cos(az), np.sin(az); ds = d0 * (d1 / d0) ** (np.arange(pasos) / (pasos - 1)); m = H * ss; dist = np.full((m, n), np.nan, np.float32); nx, ny, nz, al = [np.zeros((m, n), np.float32) for _ in range(4)]; top = np.full(n, m, int); filas = np.arange(m)[:, None]
    for d in ds:
        x, y = d * ca, d * sa; h = alto(x, y); e = d * 0.006; hx = (alto(x + e, y) - h) / e; hy = (alto(x, y + e) - h) / e; fila = np.floor((HOR - h / d * ESC) * ss).astype(int); fila = np.clip(fila, 0, m); q = np.nonzero(fila < top)[0]
        if not len(q): continue
        g = (filas >= fila[None, q]) & (filas < top[None, q]); jj, kk = np.nonzero(g); c = q[kk]; l = 1 / np.sqrt(1 + hx[c] ** 2 + hy[c] ** 2); dist[jj, c] = d; nx[jj, c] = -hx[c] * l; ny[jj, c] = -hy[c] * l; nz[jj, c] = l; al[jj, c] = h[c]; top[q] = fila[q]
    return dist, nx, ny, nz, al
def reduce_(a, ss):
    """promedia un color ss x ss -> 1 y devuelve la cobertura"""
    c, m = a; h, w = m.shape; m2 = m.reshape(h // ss, ss, w // ss, ss).astype(float); cob = m2.mean((1, 3)); col = (np.where(m[..., None], c, 0).reshape(h // ss, ss, w // ss, ss, 3)).sum((1, 3)) / np.maximum(m2.sum((1, 3)), 1)[..., None]; return col, cob

# ---------- caniaveral en silueta ----------
def hoja(c, x, y, a, l, sube, cae, g=1.3):
    """hoja larga en punta: sale hacia arriba, se arquea y la punta cuelga"""
    u = np.linspace(0, 1, 11); px, py = x + a * l * u, y - l * (sube * u - cae * u * u); tx, ty = np.gradient(px), np.gradient(py); n = np.hypot(tx, ty) + 1e-6; w = 0.5 * g * (0.55 + 0.9 * u) * np.clip(1.25 * (1 - u), 0, 1) ** 0.7 + 0.16; ox, oy = -ty / n * w, tx / n * w; c.poli(list(zip(px + ox, py + oy)) + list(zip(px - ox, py - oy))[::-1])
def penacho_(c, r, x, y, p, w):
    """pluma de la cania florecida, inclinada por el viento"""
    ii = 0.12 + 0.30 * r.random(); u = np.linspace(0, 1, 9); px, py = x + ii * p * u * u, y - p * u; c.linea(list(zip(px, py)), a=0.8)
    for k in range(int(p * 1.4)): t = 0.30 + 0.70 * r.random(); a, b = x + ii * p * t * t, y - p * t; q = w * (1.15 - t) * (0.6 + 0.8 * r.random()); c.linea([(a, b + 0.4), (a + (q if k % 2 else -q), b + (0.9 if k % 2 else 1.7) * q)], a=0.7)
def cania(c, r, x, h, esc, flor, piso=HOR + 3):
    """planta entera: tallo y hojas alternas desde abajo hasta el cogollo, cada vez mas paradas"""
    inc = (r.random() - 0.5) * 0.26; tx = lambda t: x + inc * h * t * t; y = lambda t: piso - (h + piso - HOR) * t; c.linea([(tx(t), y(t)) for t in (0, 0.3, 0.6, 0.86)], a=1.15 * esc ** 0.5); m = int(6 + 0.09 * h + 2 * r.random())
    for k in range(m):
        t = 0.34 + 0.64 * (k + r.random()) / m; ab = 1.15 - 0.85 * t; a = (-1 if k % 2 else 1) * (0.25 + 0.75 * r.random()) * (0.45 + ab); l = esc * (10 + 8 * r.random()) * (1.15 - 0.25 * t); hoja(c, tx(t), y(t), a, l, 1.25 + 0.20 * abs(a), 0.45 + 1.20 * abs(a) * (0.75 + 0.35 * r.random()), 1.0 + 0.40 * esc)
    if r.random() < flor: penacho_(c, r, tx(0.95), y(0.95), esc * (13 + 6 * r.random()), 2.1 * esc)
def canaveral(s, alto, n, esc=1.0, flor=0.12, relleno=0.70, matas=()):
    """silueta de caniaveral: masa cerrada y cresta de plantas; matas = [(x, cuantas, ancho, alto)] de primer plano"""
    r = azar(s); c = Capa(4); q = np.arange(-60, W + 61); nn = r.random(W); c.poli([(-80, H)] + [(x, HOR - relleno * alto(x % W) - 3.0 * (nn[x % W] - 0.4) * esc) for x in q] + [(W + 80, H)]); fa = r.random(4) * 6.28; zona = lambda x: 0.5 + 0.5 * np.sin(x / W * 2 * np.pi * 9 + fa[0]) * np.sin(x / W * 2 * np.pi * 4 + fa[1])
    for k in range(n): x = (k + 1.5 * r.random()) / n * W; cania(c, r, x, alto(x % W) * (0.80 + 0.26 * r.random()), esc, flor * 2.2 * zona(x) ** 1.5)
    for mx, m, an, al in matas:
        for k in range(int(1.5 * m)): d = 2 * (k + r.random()) / int(1.5 * m) - 1; cania(c, r, mx + an * d, al * (1.0 - 0.45 * abs(d) ** 3) * (0.50 + 0.56 * r.random()), 1.25, 0.20)
    return c.ya() > 0
def filo(m):
    """borde de una silueta que toca cielo abierto (de arriba o de costado)"""
    libre = np.cumsum(m, 0) == 0; v = np.zeros_like(m); v[1:] = libre[:-1]; return m & (v | np.roll(libre, 1, 1) | np.roll(libre, -1, 1))
def grueso(m, lado, n=3):
    """la silueta sigue al menos n pixeles hacia el otro lado: para no comerse cables y patas con el filo de luz"""
    r = m.copy()
    for k in range(1, n + 1): r &= np.roll(m, lado * k, 1)
    return r
def lisa(lab, a=2, b=16, abajo=(240, 250)):
    """alisa las puntas de arriba y de abajo, que el motor estira"""
    m = lab[a:b].mean((0, 1)); k = paso(a, b + 8, FY); lab = mez(np.broadcast_to(m, lab.shape), lab, k); n = lab[abajo[0]:abajo[1]].mean((0, 1)); return mez(lab, np.broadcast_to(n, lab.shape), paso(abajo[0], abajo[1], FY))

def guarda(nombre, img):
    import arte; img = np.asarray(img, np.uint8).copy(); img[img == 0] = 1; moda = lambda q: np.bincount(q.reshape(-1)).argmax(); img[:4] = moda(img[1:4]); img[251:] = moda(img[246:252]); assert img.shape == (H, W); arte.save_pic(nombre, img); print(nombre, "tonos", len(np.unique(img)), "costura", round(float(np.abs(P.PAL_LAB[img[:, 0]] - P.PAL_LAB[img[:, -1]])[:, 0].mean()), 4), "interior", round(float(np.abs(P.PAL_LAB[img[:, 500]] - P.PAL_LAB[img[:, 501]])[:, 0].mean()), 4))

# ==================== noche de luna ====================
def CIELO_LUNA():
    LX, LY, LR = 318.0, 139.0, 25.0; dx, dy = lejos(FX, LX), FY - LY; rl = np.hypot(dx, dy); az = LX / ESC; ce = np.abs(dx)
    lab = degrade([(0, T("noche", 2.6)), (60, T("noche", 3.4)), (120, T("noche", 4.5)), (175, T("noche", 6.0)), (213, T("noche", 7.8))]); lab = mez(lab, T("noche", 9.8), np.exp(-rl / 46) * 0.66 + 0.24 * np.exp(-rl / 130)); lab = mez(lab, T("noche", 2.4), 0.50 * paso(230, 500, ce) * paso(205, 90, FY))
    # nubes finas: capa alta estirada por el viento, con borde plateado cerca de la luna
    x, y, r = plano(1.0, (3.1, 1.7)); w1, w2 = fbm(11, x * 0.7, y * 0.7, 3), fbm(12, x * 0.7 + 9, y * 0.7, 3); u, v = x * 0.96 + y * 0.28, y * 0.96 - x * 0.28; n = fbm(13, u * 0.62 + 0.55 * w1, v * 2.3 + 0.9 * w2, 5, 0.55); g = fbm(14, x * 0.40 + 3, y * 0.40, 2); nub = paso(-0.05, 0.62, n + 0.55 * g + 0.10 * np.exp(-rl / 60)) * paso(4, 30, ALT) * paso(6, 40, FY); vel = np.exp(-rl / 80); luzn = T("noche", 7.0 + 6.0 * vel + 1.8 * paso(0.2, 0.9, n) - 1.6 * paso(260, 480, ce)); lab = mez(lab, luzn, nub * (0.40 + 0.40 * vel)); lab = lisa(lab); img = trama(lab, ["noche"], castigo=0.05)
    cal = nub * np.exp(-rl / 30) * (0.7 + 0.8 * n); q = (cal > 0.26) & (rl < 90); lc = mez(T("noche", 13.6), T("hueso", 13.5), paso(0.28, 0.75, cal)); img = np.where(q, trama(np.where(q[..., None], lc, lab), ["noche", "hueso"], castigo=0.05), img)
    # luna: disco con mares y crateres; las nubes le pasan por delante
    un, vn = dx / LR, dy / LR; en = rl < LR; ma = 0.75 * fbm(21, un * 1.6 + 5, vn * 1.6 + 5, 4) + 0.62 * np.exp(-((un + 0.34) ** 2 + (vn + 0.22) ** 2) / 0.10) + 0.52 * np.exp(-((un - 0.26) ** 2 + (vn + 0.36) ** 2) / 0.05) + 0.48 * np.exp(-((un + 0.12) ** 2 + (vn - 0.36) ** 2) / 0.07) + 0.34 * np.exp(-((un - 0.42) ** 2 + (vn - 0.02) ** 2) / 0.03); lu = T("hueso", 14.7 - 3.8 * paso(0.10, 0.85, ma) - 1.6 * paso(0.70, 1.0, np.hypot(un, vn)) + 0.7 * fbm(22, un * 6, vn * 6, 2))
    for a, b, k in ((0.40, 0.50, 0.14), (-0.52, 0.34, 0.10), (0.08, 0.74, 0.11), (0.66, -0.14, 0.09), (-0.12, -0.70, 0.08), (0.20, 0.22, 0.07)): e = np.hypot(un - a, vn - b) / k; lu = mez(lu, T("hueso", 15), np.exp(-((e - 1) / 0.35) ** 2) * 0.75); lu = mez(lu, T("hueso", 10), np.exp(-(e / 0.7) ** 2) * 0.5)
    lu = mez(lu, T("noche", 12.5), np.clip(nub * 1.15 - 0.15, 0, 0.75)); img = np.where(en, trama(np.where(en[..., None], lu, T("hueso", 13)), ["hueso", "noche"], castigo=0.05), img)
    libre = 1 - paso(0.10, 0.45, nub) - (rl < LR + 14); den = lambda a, b: (0.16 + 0.84 * paso(110, 420, abs(lejos(a, LX)))) * (1 - 0.6 * paso(150, 212, b)); est = estrellas(31, 640, den) + [(770 + a, 128 + b, m) for a, b, m in CRUZ]; pon_estrellas(img, est, libre)
    # cerros: la sierra alta del lado de la luna, llanura del otro
    def alto(x, y):
        d = np.hypot(x, y); a = np.arctan2(y, x); lado = 0.5 + 0.5 * np.cos(a - az + 0.12); k = paso(0.16, 0.86, lado); s_ = 0; am = 1.0; fr = 0.047
        for o in range(6): s_ = s_ + am * (1 - np.abs(ruido(41 + o, x * fr + 7.7 * o, y * fr + 3.1)) * 1.75); am *= 0.43; fr *= 2.07
        f1 = paso(17, 34, d) * paso(92, 50, d); f2 = paso(7.5, 13, d) * paso(26, 15, d); return np.maximum(0, k * (f1 * (15.5 * np.clip(s_ * 0.62 - 0.06, 0, 2) ** 1.22) + f2 * 1.55 * np.clip(s_ * 0.6, 0, 2)) + 0.16 * paso(10, 40, d) * (1 + ruido(77, x * 0.15, y * 0.15))) - 0.02
    dist, nx, ny, nz, al = panorama(alto, 6.5, 92, 480, 2); m = ~np.isnan(dist); la = az + 1.75; luz = np.clip(nx * np.cos(la) * 0.86 + ny * np.sin(la) * 0.86 + nz * 0.42, 0, 1.4); hz = paso(8, 62, np.where(m, dist, 0)); t = 1.3 + 3.4 * hz + 6.4 * luz ** 1.35 * (0.35 + 0.65 * hz); c = T("noche", t); nie = paso(7.0, 10.5, al + 4.0 * (nz - 0.62) + 1.2 * luz) * paso(0.34, 0.60, nz) * (np.where(m, dist, 0) > 22); c = mez(c, T("noche", 8.6 + 6.2 * np.clip(luz, 0, 1)), nie * 0.92); c = mez(c, T("noche", 6.4), 0.50 * hz * paso(3.2, 0.2, al)); col, cob = reduce_((c, m), 2); ti = trama(col, ["noche"], castigo=0.05); mon = (cob >= 0.5) & (FY < HOR + 1); img = np.where(mon, ti, img)
    bru = paso(20, 2, ALT) * (FY < HOR) * (0.30 + 0.45 * fbm(51, FX / 64, FY / 9, 3, per=16)); img = np.where(bru > TRAMA, ix("noche", 6), img)
    # caniaverales: fondo parejo, y adelante matas altas en algunos tramos
    sen = lambda q, k, f: np.sin(q / W * 2 * np.pi * k + f); m2 = canaveral(61, lambda q: 15 + 2.0 * sen(q, 3, 1) + 1.5 * sen(q, 8, 2), 330, 0.55, 0.12); m1 = canaveral(62, lambda q: np.maximum(6, 15 + 5 * sen(q, 2, 2.3) + 4 * sen(q, 5, 4) + 2 * sen(q, 11, 1)), 240, 1.0, 0.14, matas=[(70, 9, 26, 46), (432, 7, 20, 40), (560, 5, 14, 34), (905, 13, 40, 52)]); br = np.exp(-(ce / 210) ** 2)
    img = np.where(m2, ix("noche", 2), img); img = np.where(filo(m2) & (TRAMA < br * 1.2), ix("noche", 5), img); img = np.where(m1, ix("noche", 0) + 1, img); img = np.where(filo(m1) & (FY < HOR - 5) & (TRAMA < br * 1.1), ix("noche", 5), img)
    tt = T("noche", 1.0 + 0.9 * np.exp(-(FY - HOR) / 14) * np.exp(-(ce / 260) ** 2) + 0.35 * fbm(63, FX / 32, FY / 5, 3, per=32)); return np.where(FY >= HOR + 4, trama(lisa(tt), ["noche"], castigo=0.05), img)

# ==================== fuego y humo ====================
def columna(s, x0, w0, viento=0.35, abre=0.26, tope=230):
    """columna de humo que sube desde x0 y el viento tuerce. Devuelve densidad 0..1 y relieve (-1..1, positivo = cara iluminada desde abajo).
    El ruido va en coordenadas log-polares: los bollos crecen con la distancia sin estirarse"""
    r0 = w0 / abre; h = np.maximum(ALT, 0); K = 1.05 / abre * max(1.0, w0 / 13) ** 0.75
    def campo(ox, oy):
        X, Y = lejos(FX, x0) + viento * r0 * 0.7 + ox, np.maximum(ALT + oy, -2) + r0; r = np.hypot(X, Y); th = np.arctan2(X, Y); eje = np.arctan(viento) * (0.70 + 0.32 * np.clip(r / 210, 0, 1)); q = np.tan(np.clip(th - eje, -1.4, 1.4)) / abre; u, v = th * K, np.log(r) * K; wx, wy = 0.30 * ruido(s, u * 0.9, v * 0.9 + 3), 0.30 * ruido(s + 1, u * 0.9 + 7, v * 0.9)
        b = sum(a * (2.5 * np.abs(ruido(s + 2 + j, (u + wx) * f, (v + wy) * f)) - 0.60) for j, (a, f) in enumerate(((0.62, 0.85), (0.32, 1.9), (0.17, 4.0)))); return 1.05 * (1 - np.abs(q) ** 1.8) + 0.95 * b
    a = campo(0, 0); d = paso(0.0, 0.42, a) * paso(tope, tope * 0.45, h) * (ALT > -2); re = np.clip((a - campo(-1.5, -2.4)) * 1.35, -1, 1); return d, re
def llamas(s, F, alto=20):
    """lenguas de fuego a lo largo del horizonte: calor 0..1 por pixel; F(x) = fuerza del frente"""
    h = np.maximum(ALT + 3, 0); f = F * (0.62 + 0.75 * fbm(s, FX / 32, FY * 0 + 0.5, 3, per=32)); wx = 1.6 * ruido(s + 5, FX / 16, FY / 9 + 2, per=64); t = 0.55 + 0.75 * f - h / (alto * np.maximum(f, 0.08) + 2) + 0.80 * ruido(s + 6, (FX + 3 * wx) / 8, FY / 19, per=128) + 0.42 * ruido(s + 7, (FX + 2 * wx) / 4, FY / 9, per=256); return np.clip(t, 0, 1.2) * paso(0.05, 0.22, F)
def chispas(img, s, focos, n):
    """brasas que vuelan con el viento"""
    r = azar(s)
    for x0, w, a in focos:
        for _ in range(int(n * a)): h = 6 + 78 * a * r.random() ** 1.8; x = x0 + (r.random() + r.random() - 1) * w * 1.3 + 0.32 * h ** 1.2; j, i = int(HOR - h), int(x) % W; img[j, i] = ix("brasa", 12 - 6 * h / 84 + 2 * r.random())

# ---------- ingenio en silueta: se pinta directo con indices ----------
class Obra(Capa):
    """piezas del ingenio. f = indice del cuerpo; r = azar; v = indices de ventana encendida"""
    def __init__(s, sem): super().__init__(1); s.r = azar(sem); s.v = [ix("brasa", t) for t in (9, 10, 11)] + [ix("bronce", 11), ix("bronce", 9)]; s.apagada = ix("noche", 3)
    def ventanas(s, x, y, n, dx, w=2, h=3, prob=0.6):
        for k in range(n):
            on = s.r.random() < prob; c = int(s.v[int(s.r.random() * len(s.v))]) if on else int(s.apagada); a = round(x + k * dx); s.caja(a, y, a + w - 1, y + h - 1, c)
            if on and h > 3: s.caja(a, y + h // 2, a + w - 1, y + h // 2, int(ix("oxido", 4)))
    def chimenea(s, x, h, w, f, luz=None):
        b = HOR + 4; a = w * 0.34; s.poli([(x - w / 2, b), (x - a, HOR - h), (x + a, HOR - h), (x + w / 2, b)], f); s.caja(round(x - a - 1), HOR - h - 1, round(x + a + 1), HOR - h + 1, f); s.caja(round(x - w / 2 - 2), HOR - round(h * 0.10), round(x + w / 2 + 2), b, f)
        if luz is not None:
            for t in (0.93, 0.80, 0.55, 0.30): q = w / 2 + (a - w / 2) * t; s.caja(round(x - q), HOR - round(h * t), round(x + q), HOR - round(h * t), luz)
    def nave(s, x, w, h, t, f, techo="agua", n=0, prob=0.6, alv=4):
        """galpon: w ancho, h pared, t alto del techo"""
        x0, x1, y = round(x - w / 2), round(x + w / 2), HOR - h; s.caja(x0, y, x1, HOR + 4, f)
        if techo == "agua": s.poli([(x0 - 2, y), (x, y - t), (x1 + 2, y)], f)
        elif techo == "linterna": s.poli([(x0 - 2, y), (x - w * 0.16, y - t * 0.72), (x + w * 0.16, y - t * 0.72), (x1 + 2, y)], f); s.caja(round(x - w * 0.14), round(y - t * 1.05), round(x + w * 0.14), y, f); s.poli([(x - w * 0.17, y - t * 1.05), (x, y - t * 1.35), (x + w * 0.17, y - t * 1.05)], f); s.ventanas(round(x - w * 0.11), round(y - t * 0.98), max(2, int(w * 0.22 / 4)), 4, 2, 2, prob)
        elif techo == "sierra":
            m = max(2, int(w / 15)); q = (x1 - x0) / m
            for k in range(m): a = x0 + k * q; s.poli([(a, y), (a + q * 0.12, y - t), (a + q, y)], f)
        if n: s.ventanas(x0 + 3, y + 3, n, (w - 6) / n, 2, alv, prob)
    def tanque(s, x, h, w, f):
        a = w / 2; y = HOR - h; s.caja(round(x - a), y, round(x + a), y + round(w * 0.72), f); s.poli([(x - a - 1, y), (x, y - w * 0.32), (x + a + 1, y)], f); b = y + round(w * 0.72)
        for q in (-0.8, -0.27, 0.27, 0.8): s.linea([(x + a * q, b), (x + a * q * 1.25, HOR + 3)], f)
        m = 2
        for k in range(m): ya, yb = b + (HOR - b) * k / m, b + (HOR - b) * (k + 1) / m; s.linea([(x - a * 0.85, ya), (x + a * 0.95, yb)], f); s.linea([(x + a * 0.85, ya), (x - a * 0.95, yb)], f); s.linea([(x - a * 0.95, yb), (x + a * 0.95, yb)], f)
    def cinta(s, xa, ha, xb, hb, f, patas=3):
        """puente inclinado que sube la cania"""
        s.poli([(xa, HOR - ha), (xb, HOR - hb), (xb, HOR - hb + 5), (xa, HOR - ha + 5)], f)
        for k in range(patas): t = (k + 0.5) / patas; x = xa + (xb - xa) * t; y = HOR - ha + (ha - hb) * t + 3; s.linea([(x, y), (x - 2, HOR + 3)], f); s.linea([(x, y), (x + 2, HOR + 3)], f)
    def guinche(s, x, h, f, lado=1):
        """grua de cania con su garra"""
        s.linea([(x - 5, HOR + 3), (x, HOR - h)], f); s.linea([(x + 5, HOR + 3), (x, HOR - h)], f); s.linea([(x - 3, HOR - h * 0.45), (x + 3, HOR - h * 0.45)], f); s.linea([(x - lado * h * 0.35, HOR - h * 0.80), (x + lado * h * 0.75, HOR - h * 1.12)], f, 2); s.linea([(x, HOR - h), (x + lado * h * 0.4, HOR - h * 0.99)], f); g = x + lado * h * 0.70; s.linea([(g, HOR - h * 1.1), (g, HOR - h * 0.62)], f); s.poli([(g - 3, HOR - h * 0.52), (g, HOR - h * 0.64), (g + 3, HOR - h * 0.52), (g, HOR - h * 0.56)], f)
    def pega(s, img, solo=None):
        a = s.ya(); m = a > 0; return np.where(m, a, img), m

def CIELO_QUEMA():
    focos = [(782, 92, 1.0), (676, 46, 0.66), (306, 54, 0.62), (30, 30, 0.30), (908, 46, 0.55)]; F = np.clip(sum(a * np.exp(-(lejos(FX, x) / w) ** 2) for x, w, a in focos), 0, 1); A = np.maximum(ALT, 0)
    lab = degrade([(0, T("noche", 2.2)), (70, T("noche", 2.9)), (140, T("noche", 4.0)), (190, T("noche", 5.2)), (213, T("noche", 5.6))]); g = sum(a * np.exp(-(lejos(FX, x + 0.16 * A) / (1.45 * w + 0.75 * A)) ** 2) * np.exp(-A / (20 + 50 * a)) for x, w, a in focos)
    lab = mez(lab, T("ceniza", 4.4), 0.85 * paso(0.04, 0.42, g)); lab = mez(lab, T("sangre", 6.6), 0.85 * paso(0.16, 0.66, g)); lab = mez(lab, T("oxido", 9.0), 0.95 * paso(0.42, 0.98, g)); lab = mez(lab, T("brasa", 9.2), 0.92 * paso(0.74, 1.35, g))
    # capa alta de humo, rota: deja ver las estrellas por el lado limpio
    x, y, r = plano(1.0, (5.3, 2.9)); w1 = fbm(111, x * 0.6, y * 0.6, 3); n = fbm(112, x * 0.55 + 0.8 * w1, y * 0.95 + 0.4 * w1, 5, 0.55); limpio = np.exp(-(lejos(FX, 165) / 135) ** 2); velo = paso(0.02, 0.55, n + 0.16 - 0.75 * limpio) * paso(10, 46, ALT) * paso(4, 40, FY); n2 = fbm(112, x * 0.55 + 0.8 * w1 + 0.09, y * 0.95 + 0.4 * w1 + 0.05, 5, 0.55); re = np.clip((n - n2) * 3.0, -1, 1); cv = mez(T("ceniza", 2.8 + 1.6 * re), T("ladrillo", 5.2 + 3.0 * re), np.clip(1.5 * g + 0.25 * F, 0, 0.92)); lab = mez(lab, cv, 0.80 * velo)
    est = [(q[0], q[1], q[2]) for q in estrellas(131, 620, lambda a, b: 0.35 + 0.65 * np.exp(-(lejos(a, 165) / 170) ** 2))] + [(150 + a, 122 + b, m) for a, b, m in CRUZ]; tapa = np.maximum(velo * 1.4, paso(0.10, 0.34, g))
    # columnas de humo: naranja abajo, violeta y gris arriba
    for q, (x0, w, a, vi) in enumerate(((306, 32, 0.62, 0.55), (30, 16, 0.32, 0.50), (676, 24, 0.60, 0.62), (908, 30, 0.60, 0.60), (782, 60, 1.0, 0.70))):
        d, re = columna(140 + 9 * q, x0, w, vi, 0.30 + 0.05 * a, 130 + 110 * a); cal = np.clip(1.25 * np.exp(-np.hypot(A, 0.55 * np.maximum(np.abs(lejos(FX, x0 + 0.3 * A)) - w, 0)) / (16 + 34 * a)) + 0.10, 0, 1); luz = 0.5 + 0.5 * re; frio = mez(T("ceniza", 1.6 + 3.6 * luz), T("noche", 2.0 + 2.6 * luz), 0.35 + 0.35 * paso(60, 170, A)); tib = mez(T("sangre", 3.6 + 5.0 * luz), T("oxido", 3.2 + 7.6 * luz), paso(0.25, 0.75, cal)); c = mez(frio, tib, paso(0.10, 0.62, cal * (0.55 + 0.75 * luz))); c = mez(c, T("brasa", 6.0 + 5.0 * luz), paso(0.70, 1.15, cal * (0.45 + 0.8 * luz)) * a ** 0.5); lab = mez(lab, c, d * (0.93 - 0.35 * paso(80, 190, A))); tapa = np.maximum(tapa, d * 1.3)
    lab = lisa(lab); img = trama(lab, ["noche", "ceniza", "sangre", "ladrillo", "oxido", "brasa", "hierro"], castigo=0.16); pon_estrellas(img, est, 1 - tapa)
    t = llamas(171, F, 26); fu = trama(T("brasa", 3.5 + 10.5 * np.clip(t, 0, 1)), ["brasa"], castigo=0.02); img = np.where((t > 0.10) & (ALT > -3), fu, img); chispas(img, 172, focos, 90)
    # ingenio: planos traseros mas claros por el humo, el frente casi negro, filo encendido hacia el fuego
    o = Obra(181); a, b = int(ix("ceniza", 2)), int(ix("noche", 1)); o.apagada = int(ix("noche", 2)); o.nave(442, 54, 44, 11, a, "agua"); o.nave(556, 36, 58, 10, a, "agua", 0); o.chimenea(476, 78, 8, a, int(ix("ceniza", 1))); img, _ = o.pega(img)
    o = Obra(182); o.apagada = int(ix("noche", 3)); o.nave(488, 92, 28, 17, b, "linterna", 13, 0.62, 5); o.nave(588, 72, 25, 11, b, "sierra", 10, 0.5, 4); o.nave(410, 40, 19, 9, b, "agua", 5, 0.55, 3); o.chimenea(536, 100, 10, b, int(ix("noche", 3))); o.chimenea(628, 80, 8, b, int(ix("noche", 3))); o.tanque(656, 52, 20, b); o.cinta(362, 9, 452, 44, b, 5); o.guinche(352, 40, b, -1); o.ventanas(449, HOR - 14, 18, 4.4, 2, 3, 0.45); o.caja(480, HOR - 19, 492, HOR + 2, int(ix("brasa", 7))); o.caja(482, HOR - 17, 490, HOR + 2, int(ix("brasa", 11))); im, m = o.pega(img); nose = m & ~np.roll(m, -1, 1) & grueso(m, 1); im = np.where(nose & (TRAMA < 0.85) & (ALT > 7), ix("oxido", 7), im); izq = m & ~np.roll(m, 1, 1) & grueso(m, -1) & (FX < 470); img = np.where(izq & (TRAMA < 0.6) & (ALT > 7), ix("ladrillo", 4), im)
    d, re = columna(190, 536, 6, 0.55, 0.20, 150); hh = ALT - 100
    # humo de la chimenea alta: la misma columna, corrida a la boca
    sub = 100; d2 = np.zeros_like(d); r2 = np.zeros_like(re); d2[:H - sub] = d[sub:]; r2[:H - sub] = re[sub:]; d2 = np.where(ALT > sub, d2, 0); lb = P.PAL_LAB[img]; c = mez(T("ceniza", 3.4 + 2.6 * r2), T("oxido", 5.5 + 2.5 * r2), np.exp(-np.maximum(hh, 0) / 16) * 0.8); img = np.where(d2 > 0.25, trama(lisa(mez(lb, c, d2 * 0.85)), ["noche", "ceniza", "sangre", "oxido", "ladrillo"], castigo=0.16), img)
    # caniaverales negros a contraluz y suelo
    sen = lambda q, k, f: np.sin(q / W * 2 * np.pi * k + f); m1 = canaveral(191, lambda q: np.maximum(5, 9 + 2.5 * sen(q, 2, 0.4) + 2 * sen(q, 5, 1) + 1.5 * sen(q, 13, 3)), 300, 0.72, 0.13, matas=[(212, 8, 28, 42), (862, 9, 26, 40), (988, 7, 20, 48), (724, 4, 12, 24)]); img = np.where(m1, ix("noche", 1), img); f1 = filo(m1); img = np.where(f1 & (F > 0.10) & (TRAMA < 0.25 + F) & (ALT > 2), ix("oxido", 6), img)
    tt = mez(T("noche", 1.0 + 0.3 * fbm(193, FX / 32, FY / 5, 3, per=32)), T("sangre", 3.6), np.clip(0.95 * F * np.exp(-np.maximum(FY - HOR - 5, 0) / 11) * (0.55 + 0.7 * fbm(194, FX / 16, FY / 3, 3, per=64)), 0, 1)); return np.where(FY >= HOR + 5, trama(lisa(tt), ["noche", "sangre"], castigo=0.12), img)

# ==================== el ingenio bajo el humo ====================
def CIELO_HUMO():
    A = np.maximum(ALT, 0); luz = np.clip(0.95 * np.exp(-(lejos(FX, 262) / 150) ** 2) + 0.75 * np.exp(-(lejos(FX, 742) / 95) ** 2) + 0.35 * np.exp(-(lejos(FX, 560) / 60) ** 2), 0, 1)
    ho = degrade([(0, T("ceniza", 2.6)), (60, T("ceniza", 3.8)), (110, T("sangre", 6.0)), (150, T("ladrillo", 8.2)), (185, T("oxido", 11.6)), (213, T("brasa", 11.4))]); fr = degrade([(0, T("ceniza", 2.0)), (80, T("ceniza", 3.0)), (140, T("ceniza", 4.6)), (185, T("ladrillo", 6.4)), (213, T("oxido", 9.6))]); lab = mez(fr, ho, luz)
    # techo de humo: bollos enormes vistos de abajo, encendidos por el horizonte
    x, y, r = plano(1.0, (7.7, 3.3)); vx, vy = x * 0.92 + y * 0.39, y * 0.92 - x * 0.39; wx, wy = fbm(211, x * 0.5, y * 0.5, 3), fbm(212, x * 0.5 + 4, y * 0.5, 3)
    def campo(ox, oy): u, v = vx * 0.60 + 0.28 * wx + ox, vy * 0.78 + 0.28 * wy + oy; return sum(a * np.abs(ruido(213 + k, u * q + 3.3 * k, v * q)) for k, (a, q) in enumerate(((1.0, 1.0), (0.56, 2.1), (0.32, 4.3), (0.17, 8.9), (0.08, 17.0)))) * 1.35
    a0 = campo(0, 0); az = FX / ESC; e = 0.05; re = np.clip((a0 - campo(-e * np.cos(az) * 0.92 - e * np.sin(az) * 0.39, -e * np.sin(az) * 0.92 + e * np.cos(az) * 0.39)) * 4.2 * np.clip(r / 3, 0.5, 1.6), -1, 1); d = paso(0.30, 0.86, a0 + 0.22) * paso(3, 26, ALT); cal = np.clip(np.exp(-A / 84) * (0.46 + 0.80 * luz), 0, 1); q = np.clip(0.42 + 0.62 * re + 0.55 * cal, 0, 1.25); osc = T("ceniza", 1.4 + 4.0 * q); tib = mez(T("sangre", 3.4 + 5.2 * q), T("oxido", 3.0 + 9.0 * q), paso(0.30, 0.80, cal)); c = mez(osc, tib, paso(0.16, 0.62, cal * (0.5 + 0.9 * q))); c = mez(c, T("brasa", 8.4 + 3.0 * q), paso(0.72, 1.10, cal * q) * 0.85); lab = mez(lab, c, 0.90 * d)
    # planos del fondo, comidos por el humo
    img = trama(lisa(lab), ["noche", "ceniza", "sangre", "ladrillo", "oxido", "brasa", "cuero"], castigo=0.14); lej, med, cer = int(ix("ceniza", 4)), int(ix("ceniza", 2)), int(ix("ceniza", 0) + 1)
    o = Obra(221); o.apagada = int(ix("ceniza", 3))
    for X, h, w in ((58, 74, 7), (196, 92, 8), (214, 80, 7), (392, 66, 6), (520, 104, 9), (668, 78, 7), (846, 96, 8), (962, 70, 6)): o.chimenea(X, h, w, lej, int(ix("ceniza", 3)))
    for X, w, h, t, te in ((30, 70, 30, 9, "agua"), (128, 90, 24, 12, "sierra"), (236, 64, 38, 10, "agua"), (330, 92, 26, 12, "linterna"), (452, 80, 30, 10, "agua"), (560, 76, 40, 9, "agua"), (640, 90, 24, 12, "sierra"), (744, 70, 34, 12, "linterna"), (826, 80, 28, 10, "agua"), (920, 96, 26, 12, "sierra"), (1000, 60, 36, 10, "agua")): o.nave(X, w, h, t, lej, te, int(w / 9), 0.30, 3)
    img, m = o.pega(img)
    def penachos(img, lista, frio, s0):
        for k, (X, sub, w0, vi, ab) in enumerate(lista):
            d, re = columna(s0 + 9 * k, X, w0, vi, ab, 170); d2, r2 = np.zeros_like(d), np.zeros_like(re); d2[:H - sub], r2[:H - sub] = d[sub:], re[sub:]; d2 = np.where(ALT > sub, d2, 0); ca = np.clip(0.75 * np.exp(-A / 95) + 0.35 * luz, 0, 1); q = 0.45 + 0.5 * r2; c = mez(T("ceniza", frio + 3.4 * q), T("ladrillo", 3.0 + 6.5 * q), paso(0.42, 0.95, ca * (0.55 + 0.9 * q))); g = d2 > 0.18; img = np.where(g, trama(lisa(mez(P.PAL_LAB[img], c, d2 * 0.90)), ["noche", "ceniza", "sangre", "ladrillo", "oxido", "brasa"], castigo=0.14), img)
        return img
    img = penachos(img, [(58, 74, 6, 0.5, 0.24), (196, 92, 7, 0.55, 0.24), (392, 66, 6, 0.5, 0.22), (520, 104, 9, 0.6, 0.27), (846, 96, 8, 0.55, 0.26)], 2.4, 230)
    # plano medio: galpones con ventanas encendidas
    o = Obra(222); o.apagada = int(ix("ceniza", 1))
    for X, h, w in ((104, 88, 10), (432, 84, 9), (716, 96, 11), (900, 74, 9)): o.chimenea(X, h, w, med, int(ix("ceniza", 4)))
    for X, w, h, t, te, n in ((66, 96, 22, 12, "linterna", 11), (172, 84, 18, 13, "sierra", 9), (296, 104, 24, 16, "linterna", 13), (404, 70, 17, 10, "agua", 8), (500, 90, 20, 14, "sierra", 10), (612, 100, 25, 14, "agua", 12), (770, 88, 20, 13, "linterna", 10), (868, 80, 24, 11, "agua", 9), (976, 92, 17, 14, "sierra", 10)): o.nave(X, w, h, t, med, te, n, 0.52, 5)
    o.tanque(236, 58, 22, med); o.tanque(566, 64, 24, med); o.cinta(330, 38, 398, 66, med, 4); o.cinta(668, 14, 716, 52, med, 3); o.tanque(934, 50, 18, med); im, m = o.pega(img); img = np.where(filo(m) & grueso(m, 1, 2) & (TRAMA < 0.35 + 0.6 * luz), ix("ladrillo", 5), im); img = penachos(img, [(104, 88, 8, 0.55, 0.25), (432, 84, 8, 0.55, 0.25), (716, 96, 10, 0.6, 0.27)], 1.8, 290)
    # techos de adelante: chapa con nervaduras, postes y cables
    o = Obra(223); o.apagada = int(ix("noche", 2))
    for X, w, h, t, te, n in ((10, 120, 11, 13, "agua", 0), (142, 74, 9, 9, "sierra", 0), (356, 110, 10, 14, "agua", 0), (470, 60, 12, 8, "agua", 5), (676, 120, 9, 12, "sierra", 0), (822, 96, 12, 14, "linterna", 0), (930, 70, 8, 9, "agua", 6)): o.nave(X, w, h, t, cer, te, n, 0.5, 4)
    ps = [(88, 50), (206, 44), (300, 52), (414, 40), (540, 50), (610, 46), (742, 42), (880, 54), (1004, 46)]
    for k, (X, h) in enumerate(ps): o.linea([(X, HOR + 3), (X, HOR - h)], cer, 2); o.linea([(X - 7, HOR - h + 4), (X + 7, HOR - h + 4)], cer); o.linea([(X - 5, HOR - h + 9), (X + 5, HOR - h + 9)], cer)
    for k in range(len(ps)):
        (xa, ha), (xb, hb) = ps[k], ps[(k + 1) % len(ps)]; xb = xb + (W if xb < xa else 0)
        for of, dy in ((-6, 3), (6, 3), (4, 8)): u = np.linspace(0, 1, 40); px = xa + of + (xb - xa) * u; py = HOR - ha + dy + (ha - hb) * u + 0.10 * (xb - xa) * 4 * u * (1 - u) * 0.75; pp = list(zip(px, py)); o.linea(pp, cer); o.linea([(a - W, b) for a, b in pp], cer)
    im, m = o.pega(img); ne = m & grueso(m, 1, 2) & (np.floor(FX) % 5 < 1) & (ALT > 9) & (ALT < 24); im = np.where(ne & ~filo(m), ix("ceniza", 2), im); img = np.where(filo(m) & grueso(m, 1, 2) & (TRAMA < 0.45 + 0.6 * luz), ix("oxido", 6), im)
    tt = mez(T("ceniza", 1.2 + 0.4 * fbm(293, FX / 32, FY / 5, 3, per=32)), T("sangre", 3.4), np.clip(luz * np.exp(-np.maximum(FY - HOR - 5, 0) / 12) * (0.5 + 0.7 * fbm(294, FX / 16, FY / 3, 3, per=64)), 0, 1)); return np.where(FY >= HOR + 4, trama(lisa(tt), ["noche", "ceniza", "sangre"], castigo=0.12), img)

# ==================== amanecer frio ====================
def CIELO_ALBA():
    SX = 668.0; az = SX / ESC; dx = np.abs(lejos(FX, SX)); k = np.exp(-(dx / 175) ** 2); k2 = np.exp(-(dx / 330) ** 2); op = 1 - paso(150, 420, dx); A = np.maximum(ALT, 0)
    sol = degrade([(0, T("noche", 6.6)), (60, T("noche", 9.2)), (100, T("noche", 12.4)), (136, T("noche", 14.8)), (161, T("hueso", 14.3)), (182, T("bagazo", 14.6)), (199, T("bronce", 14.5)), (213, T("piel", 14.6))]); med = degrade([(0, T("noche", 6.2)), (70, T("noche", 8.8)), (130, T("noche", 11.8)), (170, T("noche", 14.0)), (195, T("piel", 14.6)), (213, T("piel", 13.2))]); opu = degrade([(0, T("noche", 5.6)), (70, T("noche", 7.8)), (120, T("noche", 10.0)), (150, T("ceniza", 12.0)), (170, T("piel", 13.4)), (188, T("ceniza", 11.6)), (204, T("noche", 10.6)), (213, T("noche", 10.0))]); lab = mez(mez(opu, med, k2 ** 0.6), sol, k); lab = mez(lab, T("hueso", 14.8), np.exp(-(dx / 72) ** 2 - ((FY - 208) / 40) ** 2) * 0.85)
    # cirros: hebras altas, rosadas de abajo
    x, y, r = plano(1.0, (2.2, 8.1)); u, v = x * 0.80 + y * 0.60, y * 0.80 - x * 0.60; w1 = fbm(311, x * 0.5, y * 0.5, 3); n = fbm(312, u * 0.42 + 0.7 * w1, v * 2.6 + 1.0 * w1, 5, 0.58); g = fbm(313, x * 0.33 + 5, y * 0.33, 2); ci = paso(0.12, 0.80, n + 0.55 * g) * paso(5, 34, ALT) * paso(8, 60, FY); cc = mez(T("ceniza", 13.6), T("piel", 15), paso(0.05, 0.6, k2)); cc = mez(cc, T("hueso", 15), k * 0.8); lab = mez(lab, cc, 0.72 * ci); lab = lisa(lab); img = trama(lab, ["noche", "hueso", "piel", "ceniza", "bagazo", "bronce"], castigo=0.22)
    est = estrellas(331, 90, lambda a, b: (abs(lejos(a, SX)) > 230) * (b < 105) * 1.0); pon_estrellas(img, [(a, b, m * 0.55) for a, b, m in est], 1 - paso(0.1, 0.4, ci)); lx, ly = 566, 122
    for a, b, t in ((0, 0, 15), (1, 0, 15), (0, 1, 15), (1, 1, 15), (-1, 0, 13), (2, 1, 13), (0, -1, 13), (1, 2, 13), (-2, 0, 12), (3, 1, 12), (0, -2, 12), (1, 3, 12), (0, -3, 11), (1, 4, 11)): img[ly + b, lx + a] = ix("hueso", 15) if t == 15 else ix("noche", t)
    # sierra: alta y nevada enfrente del sol, lomas bajas bajo la luz
    def alto(x, y):
        d = np.hypot(x, y); a = np.arctan2(y, x); lado = 0.5 - 0.5 * np.cos(a - az - 0.35); q = 0.24 + 0.90 * paso(0.12, 0.90, lado); s_ = 0; am = 1.0; fr = 0.050
        for o in range(6): s_ = s_ + am * (1 - np.abs(ruido(341 + o, x * fr + 5.1 * o, y * fr + 1.7)) * 1.72); am *= 0.44; fr *= 2.05
        f1 = paso(20, 36, d) * paso(96, 54, d); f2 = paso(8, 14, d) * paso(30, 17, d); f3 = paso(4.2, 6.2, d) * paso(11, 7.4, d); return np.maximum(0, f1 * q * 15.0 * np.clip(s_ * 0.60 - 0.02, 0, 2) ** 1.25 + f2 * 1.75 * np.clip(s_ * 0.55 + 0.15, 0, 2) * (0.5 + 0.7 * q) + f3 * 0.38 * (1 + ruido(377, x * 0.35, y * 0.35))) - 0.02
    dist, nx, ny, nz, al = panorama(alto, 4.0, 96, 520, 2); m = ~np.isnan(dist); D = np.where(m, dist, 0); cs, sn = np.cos(az), np.sin(az); so = np.clip(nx * cs * 0.97 + ny * sn * 0.97 + nz * 0.24, 0, 1.2); hz = paso(5, 74, D); ce = np.clip(nz, 0, 1); X2 = (np.arange(W * 2) + 0.5) / 2; kk = np.exp(-(lejos(X2, SX) / 190) ** 2)[None] * np.ones((H * 2, 1)); t = 3.0 + 7.6 * hz + 2.2 * ce * (0.4 + 0.6 * hz); c = T("noche", t); c = mez(c, T("canaveral", 3.2 + 3.0 * ce + 2.5 * so), (1 - paso(5, 22, D)) * 0.70)
    alp = paso(3.2, 9.0, al) * paso(0.10, 0.60, so) * (D > 20); c = mez(c, mez(mez(T("piel", 6.5 + 7.0 * so), T("sangre", 9.0 + 6.0 * so), 0.34), T("ceniza", 8.0 + 6.5 * so), 0.26), alp * 0.86); nie = paso(7.4, 10.4, al + 4.5 * (nz - 0.60)) * paso(0.34, 0.58, nz) * (D > 20); c = mez(c, mez(T("noche", 12.4), mez(T("piel", 15.0), T("hueso", 15.0), paso(0.45, 0.95, so)), paso(0.10, 0.42, so)), nie * 0.94); br = np.clip(paso(7.0, 0.2, al) * paso(14, 34, D), 0, 1); c = mez(c, mez(T("noche", 12.6), T("piel", 14.4), kk), br * 0.80 + 0.42 * kk * hz); col, cob = reduce_((c, m), 2); ti = trama(col, ["noche", "piel", "hueso", "ceniza", "canaveral", "bagazo", "sangre"], castigo=0.22); img = np.where((cob >= 0.5) & (FY < HOR + 2), ti, img)
    # el ingenio, chico, lejos y apagado
    o = Obra(351); fr = int(ix("noche", 5)); o.apagada = int(ix("noche", 8)); o.nave(566, 34, 13, 7, fr, "linterna", 0, 0); o.nave(596, 24, 12, 4, fr, "sierra", 0); o.chimenea(556, 38, 4, fr); o.chimenea(583, 31, 4, fr); o.tanque(614, 22, 8, fr); alba_ing = o
    # bancos de niebla entre las lomas
    ni = np.clip(paso(26, 6, ALT) * paso(-6, 2, ALT) * (0.25 + 0.95 * fbm(361, FX / 64, FY / 5, 4, per=16)), 0, 0.9); cn = mez(T("noche", 12.8), T("piel", 14.8), k); img = np.where((ni > 0.12) & (FY < HOR + 4), trama(mez(P.PAL_LAB[img], cn, ni), ["noche", "piel", "hueso", "ceniza"], castigo=0.22), img)
    img, _ = alba_ing.pega(img); ba = np.clip(paso(15, 5, ALT) * (0.45 + 0.6 * fbm(363, FX / 64, FY / 4, 3, per=16)), 0, 0.85) * (np.abs(lejos(FX, 584)) < 60); img = np.where((ba > 0.15) & (ALT > -2), trama(mez(P.PAL_LAB[img], cn, ba), ["noche", "piel", "hueso", "ceniza"], castigo=0.22), img)
    # caniaveral verde oscuro con el filo tomado por el sol
    sen = lambda q, w, f: np.sin(q / W * 2 * np.pi * w + f); m2 = canaveral(371, lambda q: 8 + 1.6 * sen(q, 3, 2) + 1.4 * sen(q, 7, 0.4), 330, 0.50, 0.14); m1 = canaveral(372, lambda q: np.maximum(3, 5 + 3 * sen(q, 2, 3.6) + 2.5 * sen(q, 5, 1)), 250, 0.95, 0.14, matas=[(118, 8, 28, 40), (486, 6, 18, 34), (820, 10, 32, 44), (946, 5, 14, 28)]); img = np.where(m2, ix("canaveral", 3), img); img = np.where(filo(m2) & (TRAMA < 0.25 + 0.8 * k2), ix("canaveral", 7), img); img = np.where(m1, ix("canaveral", 1), img); img = np.where(filo(m1) & (TRAMA < 0.15 + 0.85 * k), ix("bagazo", 7), img)
    ro = fbm(381, FX / 16, FY / 3, 3, per=64); tt = mez(T("canaveral", 1.3 + 0.9 * np.exp(-np.maximum(FY - HOR - 4, 0) / 10) + 0.7 * ro), T("bagazo", 5.0), np.clip(0.8 * k * np.exp(-np.maximum(FY - HOR - 4, 0) / 9) * (0.5 + 0.9 * ro), 0, 1)); return np.where(FY >= HOR + 4, trama(lisa(tt), ["canaveral", "noche", "bagazo"], castigo=0.12), img)

TODOS = ["CIELO_LUNA", "CIELO_QUEMA", "CIELO_HUMO", "CIELO_ALBA"]
if __name__ == "__main__":
    import time
    for n in (sys.argv[1:] or TODOS): t = time.time(); guarda(n, globals()[n]()); print("   %.1fs" % (time.time() - t))
