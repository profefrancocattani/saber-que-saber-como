"""Cielos de ZAFRA: panoramas de 1024x256 que cierran a los lados.

  python3 tools/tex/cielos.py               arma los cuatro
  python3 tools/tex/cielos.py CIELO_LUNA    arma uno (build/pics/NOMBRE.npz y build/hojas/pic_NOMBRE.png)

Fila 0 = lo mas alto (52 grados), fila 213 = horizonte. El motor estira la fila 0 hasta el cenit: las primeras filas van lisas.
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
    """dibujo a pixel con vuelta: lo que se sale por un lado entra por el otro"""
    PAD = 160
    def __init__(s): s.im = Image.new("L", (W + 2 * s.PAD, H)); s.d = ImageDraw.Draw(s.im)
    def linea(s, pts, v=255, a=1): s.d.line([(x + s.PAD, y) for x, y in pts], fill=v, width=a)
    def poli(s, pts, v=255): s.d.polygon([(x + s.PAD, y) for x, y in pts], fill=v)
    def caja(s, x0, y0, x1, y1, v=255): s.d.rectangle([x0 + s.PAD, y0, x1 + s.PAD, y1], fill=v)
    def elipse(s, x0, y0, x1, y1, v=255): s.d.ellipse([x0 + s.PAD, y0, x1 + s.PAD, y1], fill=v)
    def ya(s):
        a = np.array(s.im); p = s.PAD; r = a[:, p:p + W].copy(); r[:, -p:] = np.maximum(r[:, -p:], a[:, :p]); r[:, :p] = np.maximum(r[:, :p], a[:, p + W:]); return r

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
def canaveral(s, alto, n, largo=1.0):
    """silueta de cania: tallos, hojas arqueadas y penachos. alto(x) = pixeles sobre el horizonte. Devuelve mascara y filo de luz"""
    r = azar(s); c = Capa(); f = Capa(); xs = np.arange(-40, W + 41); c.poli([(-60, H)] + [(x, HOR - 0.62 * alto(x) - 1.2 * np.sin(x * 0.9 + s)) for x in xs] + [(W + 60, H)])
    for k in range(n):
        x = r.random() * W; h = alto(x) * (0.78 + 0.34 * r.random()); inc = (r.random() - 0.5) * 0.28; x1 = x + inc * h; y1 = HOR - h; c.linea([(x, HOR + 2), (x1, y1)])
        for q in range(4 + int(r.random() * 3)):
            t = 0.62 + 0.40 * r.random(); a = (1 if r.random() < 0.5 else -1) * (0.5 + 0.8 * r.random()); L = largo * h * (0.20 + 0.26 * r.random()); bx, by = x + inc * h * t, HOR - h * t; pts = [(bx + a * L * u, by - L * (1.15 * u - 1.25 * u * u)) for u in (0, 0.25, 0.5, 0.75, 1.0)]; c.linea(pts)
            if r.random() < 0.5: f.linea(pts[1:4])
        if r.random() < 0.22: p = h * (0.16 + 0.10 * r.random()); c.linea([(x1, y1), (x1 + inc * p + 1, y1 - p)]); c.linea([(x1 - 1, y1 - p * 0.4), (x1 + 1, y1 - p * 0.9)])
    return c.ya() > 0, f.ya() > 0

def guarda(nombre, img):
    import arte; img = np.asarray(img, np.uint8).copy(); img[img == 0] = 1; assert img.shape == (H, W); arte.save_pic(nombre, img); print(nombre, "tonos", len(np.unique(img)), "costura", round(float(np.abs(P.PAL_LAB[img[:, 0]] - P.PAL_LAB[img[:, -1]])[:, 0].mean()), 4), "interior", round(float(np.abs(P.PAL_LAB[img[:, 500]] - P.PAL_LAB[img[:, 501]])[:, 0].mean()), 4))

# ==================== noche de luna ====================
def CIELO_LUNA():
    LX, LY, LR = 318.0, 74.0, 27.0; dx, dy = lejos(FX, LX), FY - LY; rl = np.hypot(dx, dy); az = LX / ESC; dirl = np.array([np.cos(az), np.sin(az), (HOR - LY) / ESC]); dirl /= np.linalg.norm(dirl)
    lab = degrade([(0, T("noche", 3.0)), (5, T("noche", 3.0)), (90, T("noche", 4.3)), (165, T("noche", 5.6)), (200, T("noche", 6.8)), (213, T("noche", 7.4))]); lab = mez(lab, T("noche", 9.6), np.exp(-rl / 62) * 0.62 + 0.22 * np.exp(-rl / 150)); lab = mez(lab, T("noche", 2.2), 0.55 * paso(230, 500, np.abs(dx)) * paso(190, 60, FY))
    # nubes finas: capa alta estirada por el viento, con borde plateado cerca de la luna
    x, y, r = plano(1.0, (3.1, 1.7)); w1, w2 = fbm(11, x * 0.7, y * 0.7, 3), fbm(12, x * 0.7 + 9, y * 0.7, 3); u, v = x * 0.96 + y * 0.28, y * 0.96 - x * 0.28; n = fbm(13, u * 0.85 + 0.55 * w1, v * 3.0 + 0.9 * w2, 5, 0.55); g = fbm(14, x * 0.45, y * 0.45, 2); nub = paso(-0.02, 0.62, n + 0.55 * g) * paso(2, 26, ALT) * paso(3, 30, FY); vel = np.exp(-rl / 85); luzn = T("noche", 7.2 + 5.6 * vel + 1.8 * paso(0.2, 0.9, n) - 1.2 * paso(260, 480, np.abs(dx)))
    lab = mez(lab, luzn, nub * (0.42 + 0.35 * vel)); lab = mez(lab, T("hueso", 12.5), nub * paso(0.42, 0.95, np.exp(-rl / 42) * (0.75 + 0.6 * n)) * 0.55)
    # luna: disco con mares y crateres; las nubes le pasan por delante
    un, vn = dx / LR, dy / LR; en = rl < LR; ma = fbm(21, un * 1.5 + 5, vn * 1.5 + 5, 4) + 0.55 * np.exp(-((un + 0.30) ** 2 + (vn + 0.18) ** 2) / 0.10) + 0.45 * np.exp(-((un - 0.28) ** 2 + (vn + 0.32) ** 2) / 0.05) + 0.40 * np.exp(-((un + 0.10) ** 2 + (vn - 0.42) ** 2) / 0.05); lu = T("hueso", 14.6 - 3.6 * paso(0.05, 0.75, ma) - 1.7 * paso(0.72, 1.0, np.hypot(un, vn)) + 0.5 * fbm(22, un * 7, vn * 7, 2))
    for a, b, q in ((0.38, 0.45, 0.13), (-0.48, 0.30, 0.09), (0.10, 0.70, 0.10), (0.62, -0.10, 0.08), (-0.15, -0.62, 0.07)): e = np.hypot(un - a, vn - b) / q; lu = mez(lu, T("hueso", 15), np.exp(-((e - 1) / 0.35) ** 2) * 0.7); lu = mez(lu, T("hueso", 10.5), np.exp(-(e / 0.7) ** 2) * 0.45)
    lab = np.where(en[..., None], mez(lu, T("noche", 11.5), nub * 0.62), lab); lab[:4] = lab[:4].mean((0, 1)); img = trama(lab, ["noche", "hueso", "hierro"], castigo=0.12)
    libre = 1 - paso(0.10, 0.45, nub) - (rl < LR + 10); den = lambda a, b: (0.20 + 0.8 * paso(120, 420, abs(lejos(a, LX)))) * (1 - 0.75 * paso(120, 200, b)); est = estrellas(31, 520, den) + [(760 + a, 92 + b, m) for a, b, m in CRUZ]; pon_estrellas(img, est, libre)
    # cerros: la sierra alta al oeste (luna), llanura del otro lado
    def alto(x, y):
        d = np.hypot(x, y); a = np.arctan2(y, x); lado = 0.5 + 0.5 * np.cos(a - az - 0.10); k = paso(0.18, 0.80, lado); s = 0; am = 1.0; fr = 0.060
        for o in range(6): s = s + am * (1 - np.abs(ruido(41 + o, x * fr + 7.7 * o, y * fr + 3.1)) * 1.7); am *= 0.48; fr *= 2.05
        f1 = paso(14, 30, d) * paso(80, 44, d); f2 = paso(7, 13, d) * paso(26, 15, d); return np.maximum(0, k * (f1 * (11.0 * np.clip(s * 0.62 - 0.12, 0, 2) ** 1.25) + f2 * 1.55 * np.clip(s * 0.6, 0, 2)) + 0.16 * paso(10, 40, d) * (1 + ruido(77, x * 0.15, y * 0.15))) - 0.02
    dist, nx, ny, nz, al = panorama(alto, 6.5, 78, 460, 2); m = ~np.isnan(dist); luz = np.clip(nx * dirl[0] * -0.2 + ny * dirl[1] * -0.2 + nx * np.cos(az + 1.9) * 0.75 + ny * np.sin(az + 1.9) * 0.75 + nz * 0.45, 0, 1.4); hz = paso(8, 70, np.where(m, dist, 0)); t = 1.5 + 3.6 * hz + 5.0 * luz ** 1.5 * (0.55 + 0.45 * hz); c = T("noche", t); nie = paso(6.4, 8.6, al + 1.3 * (nz - 0.55) * 3) * paso(0.30, 0.62, nz) * (dist > 24); c = mez(c, T("noche", 9.6 + 5.0 * np.clip(luz, 0, 1)), nie * 0.92); c = mez(c, T("noche", 6.2), 0.35 * hz * paso(2.6, 0.2, al)); col, cob = reduce_((c, m), 2); ti = trama(col, ["noche", "hierro"], castigo=0.12); img = np.where((cob >= 0.5) & (FY < HOR + 1), ti, img)
    # bruma baja y caniaverales
    bru = paso(16, 0, ALT) * (FY < HOR) * (0.35 + 0.4 * fbm(51, FX / 64, FY / 9, 3, per=16)); lb = P.PAL_LAB[img]; img = np.where(bru > TRAMA, ix("noche", 6), img)
    h2 = lambda q: 9 + 3.0 * np.sin(q / W * 2 * np.pi * 3 + 1) + 2.0 * np.sin(q / W * 2 * np.pi * 7 + 2); h1 = lambda q: 15 + 6.0 * np.sin(q / W * 2 * np.pi * 2 + 0.6) + 4.0 * np.sin(q / W * 2 * np.pi * 5 + 4) + 2.0 * np.sin(q / W * 2 * np.pi * 11)
    m2, f2 = canaveral(61, h2, 620, 0.9); img = np.where(m2, ix("noche", 2), img); img = np.where(m2 & f2 & (np.abs(lejos(FX, LX)) < 330), ix("noche", 5), img); m1, f1 = canaveral(62, h1, 430, 1.0); img = np.where(m1, ix("noche", 0) + 1, img); ce = np.abs(lejos(FX, LX)); img = np.where(m1 & f1 & (FY < HOR - 2) & (TRAMA < 1.05 - ce / 420), ix("noche", 4), img)
    su = FY >= HOR + 4; tt = T("noche", 1.0 + 0.9 * np.exp(-(FY - HOR) / 14) * np.exp(-(ce / 260) ** 2) + 0.35 * fbm(63, FX / 32, FY / 5, 3, per=32)); return np.where(su, trama(tt, ["noche"], castigo=0.05), img)

TODOS = ["CIELO_LUNA"]
if __name__ == "__main__":
    import time
    for n in (sys.argv[1:] or TODOS): t = time.time(); guarda(n, globals()[n]()); print("   %.1fs" % (time.time() - t))
