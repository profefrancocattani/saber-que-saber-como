"""Pisos, techos y liquidos de ZAFRA pintados como campos de altura con numpy.

  python3 tools/tex/pisos.py              arma todos
  python3 tools/tex/pisos.py TIERRA AGUA  arma solo esos (deja build/tex/NOMBRE.npz y build/hojas/tex_NOMBRE.png)

Cada textura es una altura h(x, y) de 64x64 unidades que cierra en los dos sentidos, con color, brillo y emision por punto.
La luz es la misma del escultor: clave arriba a la izquierda, ambiente frio desde arriba y calido desde abajo, sombra y oclusion.
x va a la derecha, y va hacia ABAJO (como las filas), h hacia quien mira. Todo en unidades del juego.
"""
import os, sys
import numpy as np
AQUI = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(AQUI, ".."))
import palette as P, sprites as S

N, SS = 128, 4; M = N * SS; LADO = 64.0; U = LADO / M      # U = unidades por muestra
F32 = np.float32
X, Y = [a.astype(F32) for a in np.meshgrid((np.arange(M) + 0.5) * U, (np.arange(M) + 0.5) * U)]
RAMPA = {n: P.PAL[i * 16:i * 16 + 16].astype(float) for i, (n, _) in enumerate(P.RAMPS)}
IDX = {n: i * 16 for i, (n, _) in enumerate(P.RAMPS)}

# ---------- utilidades ----------
def lin(c): return P.srgb2lin(np.asarray(c, float)).astype(F32)
def hexa(s): return lin([int(s[i:i + 2], 16) for i in (0, 2, 4)])
def tono(rampa, t):
    """color lineal en el punto t (0..15) de una rampa de la paleta"""
    r = RAMPA[rampa]; t = np.clip(np.asarray(t, float), 0, 15); i = np.minimum(t.astype(int), 14); f = (t - i)[..., None]; return lin(r[i] * (1 - f) + r[i + 1] * f)
def mez(a, b, k):
    k = np.clip(k, 0, 1); a = np.asarray(a, F32); b = np.asarray(b, F32); k = np.asarray(k, F32)
    if (a.ndim == 3 or b.ndim == 3 or (a.ndim == 1 and a.shape == (3,))) and k.ndim == 2: k = k[..., None]
    return a + (b - a) * k
def paso(a, b, x): t = np.clip((x - a) / (b - a), 0, 1); return t * t * (3 - 2 * t)
def cierra(d, l=LADO): return (d + l / 2) % l - l / 2         # distancia con vuelta
def azar(s): return np.random.default_rng(s)

# ---------- ruido que cierra ----------
def perlin(s, nx, ny, x=None, y=None, lx=LADO, ly=LADO):
    """ruido de gradiente, nx por ny celdas en la baldosa; -1..1"""
    r = azar(s); a = r.random((ny, nx)) * 2 * np.pi; gx, gy = np.cos(a).astype(F32), np.sin(a).astype(F32)
    u = (X if x is None else x) * (nx / lx); v = (Y if y is None else y) * (ny / ly); i = np.floor(u).astype(int); j = np.floor(v).astype(int); fu = (u - i).astype(F32); fv = (v - j).astype(F32)
    su = fu * fu * fu * (fu * (fu * 6 - 15) + 10); sv = fv * fv * fv * (fv * (fv * 6 - 15) + 10); i %= nx; j %= ny; i1 = (i + 1) % nx; j1 = (j + 1) % ny
    a00 = gx[j, i] * fu + gy[j, i] * fv; a10 = gx[j, i1] * (fu - 1) + gy[j, i1] * fv; a01 = gx[j1, i] * fu + gy[j1, i] * (fv - 1); a11 = gx[j1, i1] * (fu - 1) + gy[j1, i1] * (fv - 1)
    p = a00 + (a10 - a00) * su; q = a01 + (a11 - a01) * su; return (p + (q - p) * sv) * 1.55
def fbm(s, nx, ny, oct=4, g=0.5, x=None, y=None):
    t = 0; n = 0; a = 1.0
    for i in range(oct):
        if nx * 2 ** i > 256 or ny * 2 ** i > 256: break
        t = t + a * perlin(s + i * 101, nx * 2 ** i, ny * 2 ** i, x, y); n += a; a *= g
    return t / n * 1.25
def cresta(s, nx, ny, oct=3, g=0.5, x=None, y=None):
    """ruido de crestas 0..1 (1 en la cresta)"""
    t = 0; n = 0; a = 1.0
    for i in range(oct): t = t + a * (1 - np.abs(perlin(s + i * 77, nx * 2 ** i, ny * 2 ** i, x, y)) * 1.6); n += a; a *= g
    return np.clip(t / n, 0, 1)
def grano(s, k=1): r = azar(s).random((M // k, M // k)).astype(F32) * 2 - 1; return np.repeat(np.repeat(r, k, 0), k, 1)
def voronoi(s, nx, ny, jit=0.9, x=None, y=None, ex=1.0):
    """celdas que cierran: (distancia al borde en unidades, id 0..n-1, vector x e y al centro)"""
    r = azar(s); px = 0.5 + (r.random((ny, nx)) - 0.5) * jit; py = 0.5 + (r.random((ny, nx)) - 0.5) * jit; cx, cy = LADO / nx, LADO / ny
    x = X if x is None else x; y = Y if y is None else y; i = np.floor(x / cx).astype(int); j = np.floor(y / cy).astype(int); best = np.full(x.shape, 1e9, F32); bx = np.zeros(x.shape, F32); by = np.zeros(x.shape, F32); bid = np.zeros(x.shape, int); vec = []
    for dj in range(-2, 3):
        for di in range(-2, 3):
            ii, jj = i + di, j + dj; wi, wj = ii % nx, jj % ny; dx = ((ii + px[wj, wi]) * cx - x).astype(F32); dy = ((jj + py[wj, wi]) * cy - y).astype(F32); d = dx * dx + dy * dy * ex; m = d < best; best = np.where(m, d, best); bx = np.where(m, dx, bx); by = np.where(m, dy, by); bid = np.where(m, wj * nx + wi, bid); vec.append((dx, dy))
    borde = np.full(x.shape, 1e9, F32)
    for dx, dy in vec:
        ex_, ey_ = dx - bx, dy - by; l = np.sqrt(ex_ * ex_ + ey_ * ey_); ok = l > 1e-3; d = (0.5 * (bx + dx) * ex_ + 0.5 * (by + dy) * ey_) / np.maximum(l, 1e-3); borde = np.where(ok, np.minimum(borde, d), borde)
    return borde, bid, bx, by
def difuso(a, r):
    """desenfoque gaussiano que cierra; r en unidades"""
    f = np.fft.fftfreq(M, U); g = np.exp(-2 * (np.pi * r) ** 2 * (f[:, None] ** 2 + f[None, :] ** 2)); a = np.asarray(a, float)
    if a.ndim == 3: return np.stack([difuso(a[..., k], r) for k in range(a.shape[2])], -1)
    return np.fft.ifft2(np.fft.fft2(a) * g).real.astype(F32)
def corre(a, dx, dy):
    """valor de a en el punto (x+dx, y+dy), unidades, al pixel mas cercano"""
    return np.roll(a, (-int(round(dy / U)), -int(round(dx / U))), (0, 1))
def reparte(s, n, sep=None, intentos=40):
    """n puntos parejos (azul) con vuelta: cada uno es el mas lejano entre varios candidatos"""
    r = azar(s); p = [r.random(2) * LADO]
    for i in range(1, n): c = r.random((intentos, 2)) * LADO; q = np.array(p); d = np.abs(c[:, None] - q[None]); d = np.minimum(d, LADO - d); m = (d ** 2).sum(-1).min(1); p.append(c[int(np.argmax(m))])
    return np.array(p)

# ---------- lienzo con altura y material ----------
class Lienzo:
    def __init__(s, h, col, esp=0.05, bri=8.0, met=0.0):
        f = lambda v: np.broadcast_to(np.asarray(v, F32), (M, M)).copy(); s.h = f(h); s.col = np.broadcast_to(np.asarray(col, F32), (M, M, 3)).copy(); s.esp = f(esp); s.bri = f(bri); s.met = f(met); s.emi = f(0); s.ecol = np.zeros((M, M, 3), F32); s.cesp = np.ones(3)
    def ventana(s, cx, cy, r):
        """recorte con vuelta alrededor de (cx, cy): indices y coordenadas locales"""
        n = int(np.ceil(r / U)) + 1; i0 = int(np.floor(cx / U)); j0 = int(np.floor(cy / U)); k = np.arange(-n, n + 1); ix = np.ix_((j0 + k) % M, (i0 + k) % M); dx = (i0 + k + 0.5) * U - cx; dy = (j0 + k + 0.5) * U - cy; return ix, np.broadcast_to(dx[None, :], (len(k), len(k))).astype(F32), np.broadcast_to(dy[:, None], (len(k), len(k))).astype(F32)
    def pone(s, ix, h, col, esp=None, bri=None, met=None, donde=None, apoya=True):
        """apoya una pieza: h sobre el suelo local si apoya, o altura absoluta. NaN o -inf = nada"""
        h = np.where(np.isfinite(h), h, -1e9); base = s.h[ix]; q = h + base if apoya else h; m = (h > 0) if apoya else (q > base)
        if donde is not None: m = m & donde
        s.h[ix] = np.where(m, q, base); c = s.col[ix]; s.col[ix] = np.where(m[..., None], col, c)
        for a, v in ((s.esp, esp), (s.bri, bri), (s.met, met)):
            if v is not None: a[ix] = np.where(m, v, a[ix])
        return m
    def tinta(s, k, col): s.col = mez(s.col, col, k)
    def arde(s, k, col): s.emi = np.maximum(s.emi, k); s.ecol = np.where((k > 0.5)[..., None], col, s.ecol)

def hebra(L, p0, p1, p2, r0, r1, col, alza=0.0, luz=0.25, esp=0.04, n=None, piso=None):
    """tallo o brizna curva (bezier) apoyada en el suelo. p en unidades; r = medio ancho; alza = altura en el medio y la punta; col(t, s) o color"""
    a, b, c = [np.array(q, float) for q in (p0, p1, p2)]; m = (a + b * 2 + c) / 4; R = max(np.hypot(*(a - m)), np.hypot(*(c - m)), np.hypot(*(b - m))) + max(r0, r1) + 0.3; ix, dx, dy = L.ventana(m[0] % LADO, m[1] % LADO, R)
    if n is None: n = max(4, int(R * 1.6))
    a, b, c = a - m, b - m, c - m; t = np.linspace(0, 1, n + 1); pts = [(1 - q) ** 2 * a + 2 * (1 - q) * q * b + q * q * c for q in t]; best = np.full(dx.shape, 1e9, F32); bt = np.zeros(dx.shape, F32); lado = np.zeros(dx.shape, F32)
    for i in range(n):
        q0, q1 = pts[i], pts[i + 1]; e = q1 - q0; l2 = max(e @ e, 1e-6); k = np.clip(((dx - q0[0]) * e[0] + (dy - q0[1]) * e[1]) / l2, 0, 1); ex, ey = dx - q0[0] - k * e[0], dy - q0[1] - k * e[1]; d = ex * ex + ey * ey; g = d < best; best = np.where(g, d, best); bt = np.where(g, (i + k) / n, bt); lado = np.where(g, (ex * -e[1] + ey * e[0]) / np.sqrt(l2), lado)
    d = np.sqrt(best); r = r0 + (r1 - r0) * bt; dentro = d < r; s = np.clip(lado / np.maximum(r, 1e-3), -1, 1); perfil = np.sqrt(np.clip(1 - (d / np.maximum(r, 1e-3)) ** 2, 0, 1)) * r
    al = alza(bt) if callable(alza) else alza; h = np.where(dentro, perfil + al, -1e9); cc = col(bt, s) if callable(col) else col
    if piso is not None: base = L.h[ix]; h = np.where(dentro, np.maximum(perfil + al + piso - base, -1e9), -1e9)
    return L.pone(ix, h, cc, esp=esp, bri=10)

# ---------- luz ----------
def revela(L, luz=(-0.45, 0.75, 0.5), clave=(1.55, 1.42, 1.18), cielo=(0.36, 0.38, 0.52), suelo=(0.24, 0.15, 0.11), borde=0.2, expo=1.0, sombra=1.0, ao=1.0, largo=9.0, brillo_frio=0.0, contraluz=1.0):
    """altura -> color. Devuelve rgb 128x128 uint8 y mascara de emision, como el escultor"""
    h = L.h; gx = (np.roll(h, -1, 1) - np.roll(h, 1, 1)) / (2 * U); gy = (np.roll(h, -1, 0) - np.roll(h, 1, 0)) / (2 * U); nz = 1 / np.sqrt(1 + gx * gx + gy * gy); nx = -gx * nz; ny = gy * nz
    k = np.array(luz, float); k /= np.linalg.norm(k); hor = np.hypot(k[0], k[1]); ndl = np.clip(nx * k[0] + ny * k[1] + nz * k[2], 0, None)
    sh = np.ones_like(h)
    if sombra > 0:
        t = 0.18
        while t < largo: g = corre(h, k[0] / hor * t, -k[1] / hor * t); sh = np.minimum(sh, paso(-1, 1, (h + t * k[2] / hor - g + 0.03) / (0.10 * t + 0.05))); t *= 1.22
        sh = 1 - (1 - sh) * sombra
    oc = 0
    for i in range(8):
        a = i * np.pi / 4 + 0.2; mx = np.zeros_like(h)
        for r in (0.3, 0.7, 1.4, 2.6, 4.4): mx = np.maximum(mx, (corre(h, np.cos(a) * r, np.sin(a) * r) - h) / r)
        oc = oc + (1 - mx / np.sqrt(1 + mx * mx))
    oc = np.clip(1 - (1 - oc / 8) * 1.35 * ao, 0, 1)
    amb = mez(np.array(suelo), np.array(cielo), ny * 0.5 + 0.5) * oc[..., None]; q = np.sqrt(0.85 ** 2 + 0.42 ** 2 + 0.25); r1 = np.clip((-0.85 * nx + 0.42 * ny - 0.5 * nz) / q, 0, 1); r2 = np.clip((0.85 * nx + 0.42 * ny - 0.5 * nz) / q, 0, 1); fr = (1 - nz) ** 2
    rim = np.array((0.34, 0.46, 0.95)) * (borde * (r1 + r2) * (0.35 + 0.65 * fr) * (0.35 + 0.65 * oc))[..., None]; hv = k + np.array([0, 0, 1.0]); hv /= np.linalg.norm(hv); nh = np.clip(nx * hv[0] + ny * hv[1] + nz * hv[2], 0, 1)
    sp = nh ** L.bri * L.esp * (L.bri + 6) * 0.045 * sh * (ndl > 0); c = L.col * (np.array(clave) * (ndl * sh)[..., None] + amb + rim); sc = mez(np.ones(3), L.col * 2.2, L.met) if np.any(L.met) else 1.0; c = c + sc * np.array(clave) * L.cesp * sp[..., None]
    if np.any(L.met): rz = 2 * nz * ny; rx = 2 * nz * nx; ev = paso(-0.3, 0.9, rz) * 0.8 + 0.25 * paso(0.2, 0.35, np.sin(rz * 9 + rx * 3)); c = c + L.col * np.array((0.9, 0.95, 1.1)) * (ev * L.met * 0.75 * oc)[..., None]
    if L.emi.max() > 0:
        e = L.ecol * np.clip(L.emi, 0, 1)[..., None]; halo = difuso(e, 0.8) * 1.2 + difuso(e, 2.2) * 1.6 + difuso(e, 5.0) * 1.2; c = c + (L.col * 1.6 + 0.012) * halo * contraluz * 1.5 * (0.35 + 0.65 * oc)[..., None]
    c = np.maximum(c * expo, 0); c = c / (1 + c * 0.18); c = np.minimum(c, 1); em = L.emi > 0.5; c = np.where(em[..., None], np.minimum(L.ecol, 1), c); return baja(c, em)
def baja(c, em=None):
    c = np.asarray(c, float).reshape(N, SS, N, SS, 3).mean((1, 3)); rgb = np.clip(np.round(P.lin2srgb(c)), 0, 255).astype(np.uint8); e = np.zeros((N, N), np.uint8) if em is None else np.round(em.reshape(N, SS, N, SS).mean((1, 3)) * 255).astype(np.uint8); return rgb, e

def nivela(rgb, em, r=6.0, k=0.75):
    """saca las manchas grandes (radio r, unidades) que delatan la repeticion, sin tocar el detalle"""
    lab = P.oklab(rgb.astype(float)); f = np.fft.fftfreq(N, LADO / N); g = np.exp(-2 * (np.pi * r) ** 2 * (f[:, None] ** 2 + f[None, :] ** 2)); m = (em < 60).astype(float); den = np.maximum(np.fft.ifft2(np.fft.fft2(m) * g).real, 1e-3)
    for c in range(3): b = np.fft.ifft2(np.fft.fft2(lab[..., c] * m) * g).real / den; lab[..., c] -= k * (b - b.mean()) * m
    return np.clip(np.round(P.unoklab(lab)), 0, 255).astype(np.uint8), em
def indices(rgb, em=None, rampas=None, **q):
    """cuantizado del proyecto, con el borde envuelto para que cierre. rampas = subconjunto permitido"""
    p = 8; w = lambda a: np.pad(a, ((p, p), (p, p)) + ((0, 0),) * (a.ndim - 2), mode="wrap"); no = P.NORMAL if rampas is None else np.array([IDX[r] + i for r in rampas for i in range(16) if IDX[r] + i > 0]); a = S.quantize(w(rgb), None if em is None else w(em), normal=no, **q); return a[p:-p, p:-p]
def guarda(nombre, idx):
    import arte; idx = idx.copy(); idx[idx == 0] = 1; arte.save_tex(nombre, idx); lab = P.PAL_LAB[idx]; print("%-10s luz %.2f (%.2f..%.2f) emite %.1f%% tonos %d" % (nombre, lab[..., 0].mean(), np.percentile(lab[..., 0], 5), np.percentile(lab[..., 0], 95), (idx >= 224).mean() * 100, len(np.unique(idx))))

# ==================== pisos ====================
def piedrita(L, cx, cy, r, s, col, plana=0.62, esp=0.08):
    """canto rodado o cascote: elipse deformada, con caras"""
    q = azar(s); a = q.random() * np.pi; e = 0.68 + 0.3 * q.random(); ix, dx, dy = L.ventana(cx, cy, r * 1.35); u = dx * np.cos(a) + dy * np.sin(a); v = (-dx * np.sin(a) + dy * np.cos(a)) / e; an = np.arctan2(v, u); f = q.random(3) * 6.28; R = r * (1 + 0.10 * np.sin(2 * an + f[0]) + 0.08 * np.sin(3 * an + f[1]) + 0.05 * np.sin(5 * an + f[2])); d = np.hypot(u, v) / R
    h = np.sqrt(np.clip(1 - d ** 2.4, 0, 1)) * r * plana; c1 = (q.random(2) - 0.5) * 0.9; h = np.minimum(h, r * plana * (0.86 + (u * c1[0] + v * c1[1]) / r)); g = perlin(s % 997 + 5, 40, 40, dx + 30, dy + 30); t = 0.86 + 0.16 * g[..., None] + (0.16 * (q.random() - 0.5)); L.pone(ix, np.where(d < 1, h, -1e9), col * t, esp=esp, bri=12)

def suela(u, v, largo, ancho):
    """distancia aproximada (unidades) a una suela de bota con taco: punta hacia +u"""
    a = largo / 10.0; b = ancho / 4.0; w = 1.92 * b - 0.30 * paso(1.2, -1.2, u / a) - 0.10 * (v > 0); pl = (np.abs((u / a - 1.55) / 3.25) ** 2.5 + np.abs(v / w) ** 2.5) ** 0.4; t = (np.abs((u / a + 3.55) / 1.38) ** 3.2 + np.abs(v / (1.50 * b)) ** 3.2) ** (1 / 3.2); return np.minimum((pl - 1) * 1.9, (t - 1) * 1.4)
def huella(L, x, y, an, largo, ancho, hondo, bota=False, s=0, filo=0.30):
    """pisada: hunde el suelo y levanta un borde. Devuelve recorte, mascara 0..1, coordenadas del pie y distancia"""
    ix, dx, dy = L.ventana(x, y, largo * 0.75); c, q = np.cos(an), np.sin(an); u = dx * c + dy * q; v = -dx * q + dy * c; n = 0.22 * perlin(700 + s, 24, 24, dx + 32, dy + 32); d = suela(u, v, largo, ancho) + n if bota else (np.hypot(u / (largo / 2), v / (ancho / 2)) - 1) * ancho * 0.45 + n
    k = paso(filo, -filo, d); b = np.exp(-((d - filo - 0.15) / 0.38) ** 2); L.h[ix] = L.h[ix] - hondo * k + hondo * 0.38 * b * (1 - k); return ix, k, u, v, d

def suelo_tierra(s, t=0.0, contraste=1.0, grietas=0.8, pisadas=16, hondo=0.30):
    """tierra apisonada: relieve bajo, pisadas viejas, grietas finas"""
    a = fbm(s, 7, 7, 4, 0.5); f = fbm(s + 1, 24, 24, 3, 0.6); g = grano(s + 2); L = Lienzo(np.minimum(0.55 * a + 0.30 * f, 0.30 + 0.12 * f) + 0.03 * g, 0.5, 0.02, 5); r = azar(s + 3)
    for k, (x, y) in enumerate(reparte(s + 4, pisadas)): huella(L, x, y, r.random() * 6.28, 8 + 2 * r.random(), 3.6 + 0.8 * r.random(), hondo * (0.8 + 0.5 * r.random()), k % 2 == 0, k, 0.55)
    d, _, _, _ = voronoi(s + 5, 14, 14, 1.0, X + 1.1 * f, Y + 1.1 * a); gr = paso(0.26, 0.0, d) * paso(-0.15, 0.4, fbm(s + 6, 8, 8, 2)) * grietas; L.h -= 0.34 * gr
    m = fbm(s + 7, 12, 12, 3); L.col = tono("cuero", 8.6 + t + contraste * (1.0 * a + 1.0 * f + 0.55 * g)); L.col = mez(L.col, tono("bagazo", 7.8 + t + contraste * (1.1 * f + 0.5 * g)), 0.42 + 0.35 * m); L.col = mez(L.col, tono("cuero", 4.8 + t), gr * 0.75); return L, r

def TIERRA():
    L, r = suelo_tierra(11, -0.5, 1.15)
    for k, (x, y) in enumerate(reparte(22, 170)): piedrita(L, x, y, 0.28 + 0.30 * r.random(), 300 + k, mez(tono("cuero", 10.5), tono("hueso", 7.8), r.random()) if k % 4 else tono("cuero", 4.5))
    for k, (x, y) in enumerate(reparte(23, 30)): piedrita(L, x, y, 0.65 + 0.75 * r.random() ** 1.6, 500 + k, mez(tono("hueso", 7.4 + 1.6 * r.random()), tono("hierro", 8.6), r.random() * 0.8))
    for k, (x, y) in enumerate(reparte(24, 58)):
        an = r.random() * 6.28; l = 1.8 + 3.6 * r.random(); d = np.array([np.cos(an), np.sin(an)]) * l / 2; c = np.array([x, y]); o = np.array([-d[1], d[0]]) * (r.random() - 0.5) * 0.7; b = 9.4 + 2.8 * r.random(); hebra(L, c - d, c + o, c + d, 0.27, 0.18, lambda t, s, b=b: tono("bagazo", b - 1.3 * np.abs(s)), alza=0.12)
    return indices(*nivela(*revela(L, expo=0.98)), rampas=["cuero", "bagazo", "hueso", "hierro"], dither=0.03, contrast=1.08, sat=0.95)

def PASTO():
    L, r = suelo_tierra(31, -1.2, 0.8, 0.4, 5)
    for k, (x, y) in enumerate(reparte(33, 90)): piedrita(L, x, y, 0.25 + 0.35 * r.random(), 900 + k, tono("cuero", 8 + 2.0 * r.random()))
    def brizna(x, y, an, l, verde, alto, gr=0.26, t0=0.0):
        d = np.array([np.cos(an), np.sin(an)]); o = np.array([-d[1], d[0]]); p = np.array([x, y]); cv = (r.random() - 0.5) * 0.8 * l; b = 9.4 + 3.2 * r.random() + t0; c = lambda t, s, b=b: mez(tono("bagazo", b - 3.2 * (1 - t) ** 2 + 0.8 * t - 0.9 * np.maximum(s, 0)), tono("canaveral", b - 0.2 - 3.0 * (1 - t) ** 2 + 0.6 * t - 0.9 * np.maximum(s, 0)), verde)
        hebra(L, p, p + d * l * 0.55 + o * cv * 0.5, p + d * l + o * cv, gr, 0.12, c, alza=lambda t: alto * (0.25 + 2.2 * t * (1 - t) + 0.15 * t))
    for x, y in reparte(35, 130): brizna(x, y, r.random() * 6.28, 1.4 + 3.0 * r.random(), 0.0, 0.10, 0.22, -1.8)
    pt = reparte(32, 88); ver = azar(36).permutation(len(pt)) / len(pt)
    for q, (x, y) in enumerate(pt):   # mata: abanico volcado hacia donde sopla, pie oscuro, largos dispares
        n = int(6 + 7 * r.random()); vi = 0.7 + 1.5 * float(perlin(37, 3, 3, np.array([[x]], F32), np.array([[y]], F32))[0, 0]) + (r.random() - 0.5) * 0.7; v = 0.85 * paso(0.45, 1.0, ver[q]); tm = (r.random() - 0.5) * 2.2
        ix, dx, dy = L.ventana(x, y, 2.2); L.col[ix] = mez(L.col[ix], tono("cuero", 3.8), 0.55 * paso(1.9, 0.3, np.hypot(dx, dy)))
        for i in range(n): de = (r.random() + r.random() + r.random() - 1.5) * 2.3; brizna(x + (r.random() - 0.5) * 1.7, y + (r.random() - 0.5) * 1.7, vi + de, (1.6 + 4.2 * r.random() ** 1.4) * (1 - 0.16 * abs(de)), v * (0.5 + 0.6 * r.random()), 0.30 + 0.55 * r.random(), 0.24 + 0.08 * r.random(), tm + 1.0 * (r.random() - 0.5))
    return indices(*nivela(*revela(L, expo=1.08, largo=6, sombra=0.8)), rampas=["cuero", "bagazo", "canaveral", "hueso"], dither=0.03, contrast=1.0, sat=0.92)

def CENIZA():
    a = fbm(51, 8, 8, 4, 0.5); f = fbm(52, 24, 24, 3, 0.6); g = grano(53); h = 0.7 * a + 0.45 * f + 0.05 * g; L = Lienzo(h, 0.5, 0.01, 4); r = azar(54); m = fbm(55, 14, 14, 3); L.col = mez(tono("hierro", 6.9 + 1.2 * a + 1.3 * f + 0.8 * g), tono("hueso", 6.0 + 1.0 * a + 1.3 * f + 0.8 * g), 0.40 + 0.5 * m); L.col = mez(L.col, tono("cuero", 3.6 + f), paso(0.05, 0.5, -h) * 0.7)
    for k, (x, y) in enumerate(reparte(56, 150)): c = tono("hueso", 9.0 + 2.6 * r.random()) if r.random() < 0.40 else tono("hierro", 1.6 + 1.8 * r.random()); piedrita(L, x, y, 0.28 + 0.42 * r.random(), 1300 + k, c, 0.45, 0.10)
    def tizon(x, y, an, l, gr, s):   # cania quemada: carbon cuarteado, nudos y lomo de ceniza
        d = np.array([np.cos(an), np.sin(an)]) * l / 2; p = np.array([x, y]); o = np.array([-d[1], d[0]]) * (r.random() - 0.5) * 0.25; nu = 3.1 + r.random()
        def col(t, q): z = t * l; n = np.abs((z / nu) % 1 - 0.5) * nu; c = tono("hierro", 2.2 + 0.8 * np.sin(z * 7 + s) + 0.8 * np.sin(z * 17 + q * 3)); c = mez(c, tono("hueso", 8.6 + 1.3 * np.sin(z * 5 + s)), paso(0.35, -0.75, q) * paso(-0.5, 0.5, np.sin(z * 2.1 + s) + 0.35) * 0.75); return mez(c, tono("hueso", 9.0), paso(0.32, 0.05, n) * 0.8)
        hebra(L, p - d, p + o, p + d, gr, gr * 0.9, col, alza=0.1, esp=0.12)
    for k, (x, y) in enumerate(reparte(57, 34)): tizon(x, y, r.random() * 6.28, 3.5 + 6.0 * r.random(), 0.45 + 0.36 * r.random(), k)
    for k, (x, y) in enumerate(reparte(58, 14)):  # tocon parado, visto de arriba: aro claro y centro negro
        R = 0.95 + 0.35 * r.random(); ix, dx, dy = L.ventana(x, y, R * 1.4); d = np.hypot(dx, dy * 1.05) / R; L.pone(ix, np.where(d < 1, 1.5 - 1.1 * paso(0.66, 0.40, d), -1e9), mez(tono("hierro", 2.2), tono("hueso", 9.6), paso(0.50, 0.72, d) * paso(1.02, 0.86, d)), 0.1)
    for k, (x, y) in enumerate(reparte(60, 34, intentos=200)):  # brasas chicas, metidas entre la ceniza; pocas llegan al amarillo
        z = (k * 0.618) % 1; R = 0.36 + 0.62 * z ** 3; ix, dx, dy = L.ventana(x, y, 2.4); n = perlin(1500 + k, 34, 34, dx + 32, dy + 32); e = 0.35 * np.sin(k * 2.4); d = np.hypot(dx * (1 + e), dy * (1 - e)) / R + 0.40 * n; v = np.clip(1 - d, 0, 1); en = d < 1; L.emi[ix] = np.maximum(L.emi[ix], en); L.ecol[ix] = np.where(en[..., None], tono("brasa", 2.5 + 3.5 * z + 6.0 * z * v ** 0.8), L.ecol[ix]); L.h[ix] -= 0.35 * paso(1.7, 0.6, d)
    return indices(*nivela(*revela(L, expo=1.02)), rampas=["hierro", "hueso", "cuero", "ceniza"], dither=0.03, contrast=1.08, sat=0.75)

def AZUCAR():
    """capa fina de azucar sobre cemento: las botas y el perro la corrieron y asoma el piso"""
    a = fbm(71, 6, 6, 3, 0.5); f = fbm(72, 20, 20, 3, 0.55); g = grano(73, 2); g1 = grano(74); L = Lienzo(0, 0.5, 0.03, 6); r = azar(75); capa = 0.80 + 0.62 * a + 0.13 * f; L.h[:] = capa; hun = np.zeros((M, M), F32)
    def rastro(n, x0, y0, sg, sep, onda, fase, abre):   # pasos en diagonal, ondulados, que siguen en la baldosa vecina
        o = []
        for k in range(n): a = 2 * np.pi * k / n; q = onda * np.sin(a + fase) + (sep if k % 2 else -sep); dq = onda * 2 * np.pi / 90.5 * np.cos(a + fase); x = x0 + 64 * k / n; o.append(((x - sg * q * 0.707) % 64, (y0 + sg * (x - x0) + q * 0.707) % 64, sg * np.pi / 4 + np.arctan(dq) + (abre if k % 2 else -abre)))
        return o
    pas = rastro(6, 0, 8, 1, 2.6, 4.2, 0.6, 0.16)
    for k, (x, y, an) in enumerate(pas): ix, m, u, v, d = huella(L, x, y, an, 10.4, 4.1, 0.62 + 0.25 * r.random(), True, 40 + k, 0.24); ra = 0.5 + 0.5 * np.sin(u * 4.6); hun[ix] = np.maximum(hun[ix], m * (0.82 - 0.40 * ra * (u > -1.6) * (d < -0.35))); L.h[ix] += 0.16 * m * ra * (u > -1.6)
    for k, (x, y, an) in enumerate(rastro(8, 1.33, 17.34, -1, 1.3, 5.0, 2.2, 0.10)):  # patas de perro: almohadilla y cuatro dedos
        ix, dx, dy = L.ventana(x, y, 4.5); c, q = np.cos(an), np.sin(an); u = dx * c + dy * q; v = -dx * q + dy * c; d = (np.hypot((u + 1.0) / 1.15, v / 1.45) - 1) * 1.2
        for i in range(4): w = i - 1.5; d = np.minimum(d, (np.hypot((u - 1.75 + 0.36 * w * w) / 0.92, (v - w * 1.18) / 0.56) - 1) * 0.6)
        m = paso(0.16, -0.14, d); hun[ix] = np.maximum(hun[ix], m * 0.95); L.h[ix] += -0.66 * m + 0.20 * np.exp(-((d - 0.45) / 0.30) ** 2)
    pisa = L.h + 0.10 * g + 0.05 * g1; ve = np.maximum(paso(0.10, -0.12, pisa), paso(0.55, 0.80, hun + 0.10 * g)); L.h = np.maximum(L.h, -0.05) + (0.07 * g + 0.05 * g1) * (1 - ve); azu = tono("hueso", 12.0 + 0.4 * a + 0.7 * f + 0.8 * g + 0.9 * g1); azu = mez(azu, tono("bagazo", 10.0 + 0.8 * g1), hun * 0.28)
    pis = tono("hierro", 6.2 + 1.2 * fbm(77, 24, 24, 3) + 0.6 * g1); pis = mez(pis, tono("hueso", 7.0 + 0.8 * g1), 0.5); pis = np.where((g > 0.72)[..., None], tono("hueso", 10.5), pis); L.col = mez(azu, pis, ve * 0.9); L.esp = 0.06 * (1 - ve)
    for k, (x, y) in enumerate(reparte(76, 60)): piedrita(L, x, y, 0.28 + 0.62 * r.random() ** 2, 1700 + k, tono("hueso", 12.2 + 1.4 * r.random()), 0.8, 0.12)
    br = grano(78, 4) > 0.965; L.col = np.where((br & (ve < 0.2) & (hun < 0.2))[..., None], tono("hueso", 15.0) * 1.5, L.col); return indices(*nivela(*revela(L, expo=0.84)), rampas=["hueso", "bagazo", "hierro"], dither=0.03, contrast=1.08, sat=0.85)

# ---------- pisos hechos por gente ----------
def CEMENTO():
    a = fbm(101, 6, 6, 4, 0.5); f = fbm(102, 26, 26, 3, 0.6); g = grano(103); g2 = grano(104, 4); r = azar(105); L = Lienzo(0.16 * a + 0.10 * f + 0.05 * g, 0.5, 0.05, 9); L.col = mez(tono("hueso", 8.1 + 0.6 * a + 0.7 * f + 0.6 * g + 0.5 * g2), tono("hierro", 9.2 + 0.7 * a + 0.8 * f + 0.7 * g + 0.5 * g2), 0.66 + 0.10 * fbm(106, 9, 9, 3))
    w1, w2 = fbm(107, 12, 12, 4, 0.6), fbm(108, 12, 12, 4, 0.6); d, i, _, _ = voronoi(109, 3, 3, 0.9, X + 2.6 * w1, Y + 2.6 * w2); an = 0.20 + 0.16 * fbm(110, 10, 10, 2); k1 = paso(an + 0.10, an - 0.10, d) * paso(-0.10, 0.22, fbm(111, 5, 5, 2)); d2, _, _, _ = voronoi(112, 9, 9, 1.0, X + 1.6 * w2, Y + 1.6 * w1); k2 = paso(0.20, 0.03, d2) * paso(5.0, 1.0, d) * paso(0.05, 0.35, fbm(113, 7, 7, 2)); k = np.maximum(k1, k2 * 0.7); L.h -= 0.75 * k + 0.16 * paso(1.1, 0.2, d) * k1.max() * paso(0.0, 0.4, f)
    L.col = mez(L.col, tono("hierro", 2.5), k * 0.85)
    for q, (x, y) in enumerate(reparte(114, 120)): R = 0.22 + 0.35 * r.random() ** 2; ix, dx, dy = L.ventana(x, y, 1.2); p = paso(1.1, 0.7, np.hypot(dx, dy) / R); L.h[ix] -= 0.30 * p; L.col[ix] = mez(L.col[ix], tono("hierro", 4.5) if q % 3 else tono("hueso", 11.5), p * 0.7)
    L_ac = np.zeros((M, M), F32)
    for q, (x, y) in enumerate(reparte(115, 26)):   # aceite: gotas y charquitos con borde
        R = 0.5 + 2.9 * r.random() ** 2.2; ix, dx, dy = L.ventana(x, y, R * 2.1); es = 1 + 0.45 * r.random(); an_ = r.random() * 3.14; d = np.hypot((dx * np.cos(an_) + dy * np.sin(an_)) / es, (dy * np.cos(an_) - dx * np.sin(an_)) * es ** 0.5) / R + 0.42 * perlin(1200 + q, 12, 12, dx + 32, dy + 32) + 0.20 * perlin(1300 + q, 36, 36, dx + 32, dy + 32); L_ac[ix] = np.maximum(L_ac[ix], paso(1.0, 0.80, d) * (0.50 + 0.50 * paso(0.75, 0.25, d)))
        for _ in range(3): an_ = r.random() * 6.28; u = R * (1.2 + 1.4 * r.random()); ix, dx, dy = L.ventana((x + np.cos(an_) * u) % LADO, (y + np.sin(an_) * u) % LADO, 1.0); L_ac[ix] = np.maximum(L_ac[ix], 0.8 * paso(1.1, 0.8, np.hypot(dx, dy) / (0.2 + 0.35 * r.random())))
    L.col = L.col * (1 - 0.78 * L_ac[..., None] * np.array([0.92, 1.0, 1.06])); L.esp += 0.10 * L_ac; L.bri += 14 * L_ac; return indices(*nivela(*revela(L, expo=0.96), k=0.6), rampas=["hierro", "hueso", "ceniza"], dither=0.03, contrast=1.08, sat=0.8)

def LAJA():
    w1, w2 = fbm(121, 7, 7, 3, 0.55), fbm(122, 7, 7, 3, 0.55); f = fbm(123, 26, 26, 3, 0.6); g = grano(124); r = azar(125); d, i, bx, by = voronoi(126, 4, 5, 0.86, X + 1.1 * w1, Y + 1.1 * w2, 1.0); d = d + 0.16 * f; n = 20; q = r.random((n, 6)); inc = (q[:, 0:2] - 0.5) * 0.07; alto = 1.05 + 0.45 * q[:, 2]
    capa = fbm(127, 9, 14, 3, 0.5, X + 7 * q[i, 3], Y + 9 * q[i, 4]); esc = np.floor(capa * 3.2 + 0.5) / 3.2; esc = 0.6 * esc + 0.4 * capa; pl = alto[i] + inc[i, 0] * bx + inc[i, 1] * by + 0.30 * esc + 0.10 * f + 0.03 * g; canto = 1 - np.clip(1 - (d - 0.42) / 1.0, 0, 1) ** 2.2; junta = 0.12 * f + 0.10 * w1; h = np.where(d > 0.42, junta + np.maximum(pl - junta, 0.2) * np.clip(canto, 0, 1) ** 0.7, junta)
    pal = [("hierro", 8.8), ("hueso", 7.0), ("ceniza", 7.6), ("hierro", 7.6), ("cuero", 8.6), ("hueso", 7.7)]; col = np.zeros((M, M, 3), F32)
    for k in range(n): m = i == k; rp, t = pal[int(q[k, 5] * 5.99)]; tt = t + (q[k, 2] - 0.5) * 1.2 + 0.9 * esc + 0.8 * f + 0.5 * g; col = np.where(m[..., None], mez(tono(rp, tt), tono("hierro", tt + 0.4), 0.35), col)
    ju = mez(tono("cuero", 6.6 + 1.4 * f + 0.9 * g), tono("canaveral", 7.2 + 1.7 * f + 1.0 * g), paso(-0.05, 0.30, fbm(128, 9, 9, 2)) * 0.9); col = mez(ju, col, paso(0.30, 0.55, d)); L = Lienzo(h, col, 0.10, 14)
    gr = paso(0.15, 0.0, voronoi(129, 8, 8, 1.0, X + 1.4 * w2 + 1.0 * f, Y + 1.4 * w1)[0]) * paso(0.18, 0.42, fbm(130, 6, 6, 2)) * (d > 0.5); L.h -= 0.35 * gr; L.col = mez(L.col, tono("hierro", 3), gr * 0.6)
    for k, (x, y) in enumerate(reparte(131, 70)):
        ix, dx, dy = L.ventana(x, y, 0.2)
        if d[ix].mean() < 0.4: piedrita(L, x, y, 0.3 + 0.3 * r.random(), 2100 + k, tono("hueso", 8 + 2 * r.random()))
    return indices(*nivela(*revela(L, expo=0.98), r=9, k=0.5), rampas=["hierro", "hueso", "ceniza", "cuero", "canaveral"], dither=0.03, contrast=1.08, sat=0.95)

def hoja_d(u, v, l0, l1, w): """hoja (vesica) entre l0 y l1 sobre el eje u; <0 adentro"""; c = (l0 + l1) / 2; h = (l1 - l0) / 2; k = (h * h - w * w) / (2 * w); return np.hypot(u - c, np.abs(v) + k) - (k + w)
def estadio(u, v, l, r): return np.hypot(np.maximum(np.abs(u) - l, 0), v) - r

def BALDOSA():
    """calcareo de 16 unidades; cuatro piezas arman una rosa de hojas de cania con un eslabon por centro"""
    r = azar(141); f = fbm(142, 26, 26, 3, 0.6); g = grano(143); des = fbm(144, 5, 5, 4, 0.55) + 0.35 * f; ti = np.floor(X / 16).astype(int); tj = np.floor(Y / 16).astype(int); q = azar(145).random((4, 4, 6)); tq = q[tj, ti]; lx, ly = X - ti * 16 - 8, Y - tj * 16 - 8; a = cierra(X - 16 + (tq[..., 0] - 0.5) * 0.30, 32); b = cierra(Y - 16 + (tq[..., 1] - 0.5) * 0.30, 32); R = np.hypot(a, b); m, n = np.maximum(np.abs(a), np.abs(b)), np.minimum(np.abs(a), np.abs(b)); u2, v2 = (np.abs(a) + np.abs(b)) / 2 ** 0.5, (np.abs(a) - np.abs(b)) / 2 ** 0.5; aa = 0.22
    k = lambda d: paso(aa, -aa, d); FON = tono("hueso", 9.8 + 0.6 * f + 0.4 * g); ROJ = tono("ladrillo", 8.6 + 0.7 * f + 0.5 * g); AZU = tono("verdin", 5.6 + 0.6 * f + 0.5 * g); OCR = tono("bronce", 9.6 + 0.6 * f + 0.5 * g); NEG = tono("hierro", 3.6 + 0.6 * f + 0.4 * g); c = FON
    e = np.hypot(16 - np.abs(a), 16 - np.abs(b)); c = mez(c, OCR, k(np.abs(R - 12.6) - 0.55)); c = mez(c, AZU, k(e - 7.0)); c = mez(c, FON, k(np.abs(e - 5.7) - 0.42)); ea, eb = 16 - np.abs(a), 16 - np.abs(b); c = mez(c, FON, k(np.minimum(hoja_d(ea, eb, -4.9, 4.9, 1.05), hoja_d(eb, ea, -4.9, 4.9, 1.05)))); c = mez(c, ROJ, k(np.maximum(np.abs(ea), np.abs(eb)) - 1.1))
    c = mez(c, AZU, k(hoja_d(m, n, 3.2, 12.2, 1.9))); c = mez(c, FON, k(np.abs(n) - 0.24) * (m > 4.4) * (m < 10.4)); c = mez(c, ROJ, k(hoja_d(u2, v2, 3.0, 11.0, 1.55))); c = mez(c, FON, k(np.abs(v2) - 0.20) * (u2 > 4.2) * (u2 < 9.0)); c = mez(c, NEG, k(R - 3.3)); c = mez(c, FON, k(np.abs(R - 2.1) - 0.45)); c = mez(c, ROJ, k(R - 0.85))
    # desgaste: el dibujo se come y queda el cemento; mas en el medio de cada pieza y donde se camina
    ga = paso(0.10, 0.75, des + 0.55 * (tq[..., 2] - 0.55) - 0.25 * (np.maximum(np.abs(lx), np.abs(ly)) / 8) ** 4); c = mez(c, mez(FON, tono("hueso", 8.0 + 0.9 * f + 0.6 * g), 0.80), ga * 0.72); c = c * (0.88 + 0.20 * tq[..., 3])[..., None]; mu = paso(-0.1, 0.7, fbm(146, 9, 9, 4) + 0.35 * f + 0.35 * np.clip(np.maximum(np.abs(lx), np.abs(ly)) / 8 - 0.55, 0, 1)); c = mez(c, c * tono("cuero", 11.0) * 1.7, mu * 0.62)
    bor = 8 - np.maximum(np.abs(lx), np.abs(ly)); L = Lienzo(0, c, 0.10, 18); L.h = 0.45 + 0.22 * tq[..., 4] + 0.015 * (lx * (tq[..., 5] - 0.5) + ly * (tq[..., 2] - 0.5)) - 0.35 * np.clip(1 - (bor - 0.18) / 0.55, 0, 1) ** 2 + 0.05 * f * ga + 0.02 * g; ju = paso(0.24, 0.12, bor); L.h = L.h * (1 - ju) + (-0.15 + 0.1 * f) * ju; L.col = mez(L.col, tono("cuero", 4.2 + f), ju * 0.92)
    for k_, (x, y) in enumerate(reparte(147, 15)):   # esquinas y cantos saltados
        x, y = (np.round(x / 16) * 16, y) if k_ % 2 else (x, np.round(y / 16) * 16); Rr = 0.5 + 1.1 * r.random(); ix, dx, dy = L.ventana(x % LADO, y % LADO, Rr * 1.8); d = np.hypot(dx, dy) / Rr + 0.4 * perlin(1900 + k_, 26, 26, dx + 32, dy + 32); p = paso(1.0, 0.8, d); L.h[ix] -= 0.35 * p; L.col[ix] = mez(L.col[ix], tono("hueso", 7.2), p * 0.8)
    d, _, _, _ = voronoi(148, 4, 4, 1.0, X + 1.4 * f + 1.2 * des, Y + 1.4 * f); gr = paso(0.16, 0.02, d) * (tq[..., 2] > 0.70); L.h -= 0.25 * gr; L.col = mez(L.col, tono("cuero", 4), gr * 0.75); return indices(*nivela(*revela(L, expo=0.93), r=10, k=0.5), rampas=["hueso", "ladrillo", "verdin", "bronce", "hierro", "cuero", "bagazo"], dither=0.028, contrast=1.05, sat=0.95)

def MOSAICO():
    """damero de marmol: cada pieza con su propia veta, juntas negras y mugre pisada"""
    r = azar(161); f = fbm(162, 26, 26, 3, 0.6); g = grano(163); ti = np.floor(X / 16).astype(int); tj = np.floor(Y / 16).astype(int); q = azar(164).random((4, 4, 8)); tq = q[tj, ti]; lx, ly = X - ti * 16 - 8, Y - tj * 16 - 8; osc = ((ti + tj) & 1) == 1; ox, oy = tq[..., 0] * 64, tq[..., 1] * 64; gi = tq[..., 2] > 0.5; vx, vy = np.where(gi, lx, ly) + ox, np.where(gi, ly, -lx) + oy
    w = fbm(165, 6, 6, 4, 0.55, vx, vy); w2 = fbm(166, 6, 6, 4, 0.55, vx + 11, vy); v1 = np.abs(perlin(167, 5, 8, vx + 5.5 * w, vy + 5.5 * w2)); v2 = np.abs(perlin(168, 11, 15, vx + 3.5 * w2, vy + 3.5 * w)); ve = paso(0.16, 0.0, v1) * 0.9 + paso(0.12, 0.0, v2) * 0.40 * paso(-0.3, 0.4, w); nu = 0.5 + 0.5 * w
    cl = mez(tono("hueso", 11.2 + 1.2 * w + 0.35 * f + 0.25 * g), tono("hierro", 12.4 + 0.9 * w), 0.40); cl = mez(cl, tono("hierro", 7.6 + 1.0 * w2), np.clip(ve, 0, 1) * 0.62); vf = paso(0.075, 0.0, v1) * 0.85 + paso(0.05, 0.0, v2) * 0.45 * paso(-0.2, 0.4, w); ne = mez(tono("hierro", 3.6 + 1.3 * w + 0.5 * f + 0.4 * g), tono("verdin", 3.0 + 1.3 * w), 0.30 + 0.20 * w2); ne = mez(ne, mez(tono("verdin", 9.0 + 1.5 * w2), tono("hueso", 9.0), 0.45), np.clip(vf, 0, 1) * 0.62); c = np.where(osc[..., None], ne, cl) * (0.92 + 0.16 * tq[..., 3])[..., None]
    bor = 8 - np.maximum(np.abs(lx), np.abs(ly)); mu = paso(-0.05, 0.75, fbm(169, 9, 9, 4) + 0.35 * f + 0.55 * np.clip(1 - bor / 2.2, 0, 1)); c = mez(c, mez(tono("cuero", 6.0), tono("hierro", 5.5), 0.5), mu * np.where(osc, 0.34, 0.52)); L = Lienzo(0, c, 0.16, 26); L.esp *= 1 - 0.8 * mu; L.h = 0.5 + 0.14 * tq[..., 4] + 0.010 * (lx * (tq[..., 5] - 0.5) + ly * (tq[..., 6] - 0.5)) - 0.30 * np.clip(1 - (bor - 0.10) / 0.40, 0, 1) ** 2; ju = paso(0.20, 0.08, bor); L.h -= 0.45 * ju; L.col = mez(L.col, tono("cuero", 2.6), ju * 0.95)
    d, _, _, _ = voronoi(170, 3, 4, 1.0, X + 1.8 * fbm(171, 9, 9, 4), Y + 1.8 * fbm(172, 9, 9, 4)); gr = paso(0.15, 0.02, d) * (tq[..., 7] > 0.55); L.h -= 0.22 * gr; L.col = mez(L.col, tono("cuero", 3.6), gr * 0.8)
    for k_, (x, y) in enumerate(reparte(173, 11)): x, y = np.round(x / 16) * 16, np.round(y / 16) * 16 + (0 if k_ % 2 else 5 * (r.random() - 0.5)); R = 0.7 + 1.0 * r.random(); ix, dx, dy = L.ventana(x % LADO, y % LADO, R * 1.8); p = paso(1.0, 0.8, np.hypot(dx, dy) / R + 0.45 * perlin(1950 + k_, 26, 26, dx + 32, dy + 32)); L.h[ix] -= 0.40 * p; L.col[ix] = mez(L.col[ix], tono("hueso", 6.6), p * 0.75); L.esp[ix] *= 1 - p
    return indices(*revela(L, expo=0.90), rampas=["hueso", "hierro", "verdin", "cuero"], dither=0.03, contrast=1.05, sat=0.85)

def ALFOMBRA():
    """alfombra de sala: panos de 64 con guarda de eslabones y nudos de cania, muy pisada"""
    px = (np.arange(N) + 0.5) / 2; x, y = np.meshgrid(px, px); ex, ey = np.minimum(x, 64 - x), np.minimum(y, 64 - y); e = np.minimum(ex, ey); l = np.where(ex < ey, y, x); a, b = np.abs(x - 32), np.abs(y - 32); cl = np.full((N, N), 1)          # 0 oscuro, 1 rojo, 2 oro, 3 crudo, 4 indigo, 5 rojo vivo
    pon = lambda m, v: cl.__setitem__(m, v); pon(e < 11.5, 0); pon((e >= 11.5) & (e < 12.5), 2); pon((e >= 1.5) & (e < 2.5), 2); pon((e >= 9.5) & (e < 10.0), 2); u = (l - 8) % 16 - 8; v = e - 6.0; ban = (e > 2.5) & (e < 9.5); pon(ban, 5); esq = (ex < 12.5) & (ey < 12.5)
    pon(ban & ~esq & (estadio(u, v, 1.9, 2.3) < 0), 3); pon(ban & ~esq & (estadio(u, v, 1.9, 1.0) < 0), 0); u8 = np.abs(np.abs(u) - 8); pon(ban & ~esq & (u8 + np.abs(v) < 2.3), 2); pon(ban & ~esq & (u8 + np.abs(v) < 1.1), 4); pon(ban & ~esq & (np.abs(v) < 0.5) & (u8 > 2.2) & (np.abs(u) > 4.2), 2)
    cx, cy = ex - 6, ey - 6; ce = esq & (ex > 2.5) & (ey > 2.5) & (np.maximum(np.abs(cx), np.abs(cy)) < 5.6); pon(esq & (ex >= 2.5) & (ey >= 2.5), 4); pon(esq & ((np.abs(ex - 2) < 0.5) & (ey > 1.5) | (np.abs(ey - 2) < 0.5) & (ex > 1.5)), 2); rc = np.hypot(cx, cy); pon(ce & (np.abs(cx) + np.abs(cy) < 4.2), 3); pon(ce & (np.abs(cx) + np.abs(cy) < 3.0), 5); pon(ce & (rc < 1.0), 2)
    cam = e >= 12.5; k = (a + b); pon(cam & (np.abs(k - 17.0) < 0.75), 2); pon(cam & (np.abs(k - 14.0) < 0.5), 0); pon(cam & (k < 13.5), 5)      # rombo central
    ra = np.hypot(a, b); mm, nn = np.maximum(a, b), np.minimum(a, b); d1, d2 = (a + b) / 2 ** 0.5, np.abs(a - b) / 2 ** 0.5
    pon(cam & (hoja_d(mm, nn, 3.2, 11.5, 1.75) < 0), 3); pon(cam & (hoja_d(mm, nn, 4.6, 10.0, 0.7) < 0), 0); pon(cam & (hoja_d(d1, d2, 3.0, 8.2, 1.5) < 0), 2); pon(cam & (ra < 3.1), 0); pon(cam & (np.abs(ra - 2.0) < 0.6), 3)
    fx, fy = np.abs((x - 32) % 8 - 4), np.abs((y - 32) % 8 - 4); alt = (np.floor((x - 32) / 8) + np.floor((y - 32) / 8)).astype(int) & 1; fue = cam & (k > 19.0); pon(fue & (fx + fy < 1.6) & (alt == 0), 2); pon(fue & (fx + fy < 1.6) & (alt == 1), 0); pon(fue & (fx + fy < 0.6), 5)
    cl = np.repeat(np.repeat(cl, SS, 0), SS, 1); f = fbm(182, 32, 32, 2, 0.6); hil = np.repeat(np.repeat(azar(183).random((N, N)) * 2 - 1, SS, 0), SS, 1).astype(F32); fila = np.repeat(azar(184).random(N) * 2 - 1, SS)[:, None]; tr = 0.8 * hil + 0.5 * fila + 0.5 * f; gas = paso(0.0, 0.9, fbm(185, 5, 5, 4, 0.55) + 0.25 * f); tonos = [("sangre", 3.4), ("sangre", 6.3), ("bronce", 8.0), ("hueso", 8.6), ("noche", 3.8), ("sangre", 7.5)]; c = np.zeros((M, M, 3), F32)
    for n_, (rp, t) in enumerate(tonos): c = np.where((cl == n_)[..., None], tono(rp, t + 0.75 * tr), c)
    c = mez(c, tono("cuero", 8.6 + 0.9 * tr), gas * 0.46); pe = paso(0.42, 0.62, fbm(186, 10, 10, 3) + 0.30 * hil); c = mez(c, tono("bagazo", 8.2 + 1.2 * tr), pe * 0.55); c = c * (1 - 0.25 * paso(0.1, 0.8, fbm(187, 7, 7, 3)))[..., None]
    pu = np.sin((X * 2 % 1) * np.pi) * np.sin((Y * 2 % 1) * np.pi); L = Lienzo(0.16 * pu * (1 - 0.6 * pe) + 0.10 * hil * 0.5 - 0.15 * pe + 0.30 * fbm(188, 4, 4, 2), c, 0.0, 4); return indices(*nivela(*revela(L, expo=1.0, borde=0.1), r=12, k=0.4), rampas=["sangre", "bronce", "hueso", "noche", "piel", "bagazo", "cuero", "ladrillo"], dither=0.02, contrast=1.08, sat=1.0, sharpen=0.2)

def ROCA():
    """roca viva del sotano: caras quebradas a pico, grietas y sales"""
    w1, w2 = fbm(201, 7, 7, 4, 0.55), fbm(202, 7, 7, 4, 0.55); f = fbm(203, 24, 24, 3, 0.6); g = grano(204); h = np.zeros((M, M), F32); tot = np.zeros((M, M), F32)
    for s_, nx, ny, amp in ((205, 5, 4, 1.0), (206, 9, 8, 0.50), (207, 17, 15, 0.22)): d, i, bx, by = voronoi(s_, nx, ny, 1.0, X + 2.0 * w1 * amp, Y + 2.0 * w2 * amp); q = azar(s_ + 50).random((nx * ny, 3)); C = LADO / nx; h = h + amp * ((q[i, 0] - 0.5) * 1.1 * bx + (q[i, 1] - 0.5) * 1.1 * by + 2.0 * (q[i, 2] - 0.5)) * 0.60 - amp * 0.9 * paso(0.35, 0.0, d); tot = tot + amp * (q[i, 2] - 0.5)
    h = h + 0.30 * f + 0.06 * g; L = Lienzo(h, 0.5, 0.07, 12); m = fbm(208, 9, 9, 3); t = 6.9 + 1.2 * tot + 0.9 * f + 0.5 * g; c = mez(tono("hierro", t + 0.7), tono("ceniza", t), 0.45 + 0.4 * m); c = mez(c, tono("cuero", t - 0.2), paso(-0.1, 0.6, fbm(209, 8, 8, 3)) * 0.55); c = mez(c, tono("hueso", 9.5 + f), paso(0.35, 0.65, fbm(210, 11, 11, 4) + 0.2 * f) * 0.35); L.col = c; return indices(*nivela(*revela(L, expo=1.0, largo=12), r=8, k=0.7), rampas=["hierro", "ceniza", "cuero", "hueso"], dither=0.03, contrast=1.05, sat=0.8)

# ---------- liquidos ----------
def pendiente(h): return (np.roll(h, -1, 1) - np.roll(h, 1, 1)) / (2 * U), (np.roll(h, -1, 0) - np.roll(h, 1, 0)) / (2 * U)
def banda(x, c, a): return np.exp(-((x - c) / a) ** 2)
def ampolla(L, x, y, R, s):
    """ampolla entera: cupula de melaza con luz adentro, borde encendido abajo y destello arriba"""
    ix, dx, dy = L.ventana(x, y, R * 1.8); d = np.hypot(dx, dy) / R + 0.03 * perlin(2300 + s, 20, 20, dx + 32, dy + 32); m = d < 1; lu = np.clip((dx * 0.62 + dy * 0.78) / R, -1, 1); base = L.h[ix].mean(); L.h[ix] = np.where(m, base + 0.45 * np.sqrt(np.clip(1 - d * d, 0, 1)) * R, L.h[ix]); so = paso(1.45, 1.0, d); L.col[ix] = L.col[ix] * (1 - 0.75 * so)[..., None]; L.emi[ix] = np.where((d < 1.22), 0, L.emi[ix])
    c = mez(tono("melaza", 5.0 + 4.0 * lu + 1.5 * d), tono("oxido", 9.0 + 4 * lu), paso(0.0, 0.8, lu)); L.col[ix] = np.where(m[..., None], c, L.col[ix]); fu = m & (d > 0.52) & (lu > 0.30); de = np.hypot(dx / R + 0.38, dy / R + 0.42) < max(0.17, 0.22 / R); L.emi[ix] = np.where(m, fu * 1.0, L.emi[ix]); L.ecol[ix] = np.where(fu[..., None], tono("brasa", 3.0 + 9.5 * np.clip((lu - 0.30) / 0.65, 0, 1) * paso(0.45, 0.80, d)), L.ecol[ix]); L.col[ix] = np.where((m & de)[..., None], tono("bronce", 14.5) * 1.2, L.col[ix])
def crater(L, x, y, R, s):
    """ampolla recien rota: labio levantado y fuego en el fondo"""
    ix, dx, dy = L.ventana(x, y, R * 2.0); d = np.hypot(dx, dy) / R + 0.09 * perlin(2400 + s, 22, 22, dx + 32, dy + 32); base = L.h[ix].mean(); k = d < 1.55; L.h[ix] = np.where(k, base + 0.75 * banda(d, 1.12, 0.22) * R ** 0.6 - 0.6 * paso(0.95, 0.6, d), L.h[ix]); en = d < 0.88; v = np.clip(1 - d / 0.88, 0, 1); L.emi[ix] = np.where(d < 1.5, en * 1.0, L.emi[ix]); L.ecol[ix] = np.where(en[..., None], tono("brasa", 3.0 + 9.0 * v ** 0.7), L.ecol[ix]); L.col[ix] = np.where((d < 1.45)[..., None], tono("melaza", 3.5 + 6.0 * banda(d, 1.10, 0.14)), L.col[ix])

def MELAZA(s=29000):   # semilla elegida: reparte parejo las vetas al repetirse
    """melaza hirviendo: lomos negros brillosos que se corren, grietas con fuego y ampollas"""
    w1, w2 = fbm(301 + s, 3, 3, 3, 0.5), fbm(302 + s, 3, 3, 3, 0.5); x2, y2 = X + 7.0 * w1, Y + 7.0 * w2; v1, v2 = fbm(303 + s, 4, 4, 2, 0.5, x2, y2), fbm(304 + s, 4, 4, 2, 0.5, x2, y2); x3, y3 = X + 6.0 * v1, Y + 6.0 * v2; n1 = perlin(306 + s, 5, 5, x3, y3); f = fbm(308 + s, 20, 20, 2); pl = np.sin(n1 * 8.0 + 2.5 * v1); h = 1.2 * n1 + 0.40 * pl + 0.6 * v2; gx, gy = pendiente(h); q = gx * 0.52 + gy * 0.85
    gr = np.abs(n1 + 0.05 * f); ab = paso(-0.30, 0.20, fbm(310 + s, 9, 9, 2)); anc = 0.045 + 0.030 * ab; ve = np.clip(1 - gr / anc, 0, 1) * paso(0.05, 0.30, ab); t = 2.4 + 0.8 * pl + 0.8 * v1 + 0.3 * f; c = tono("melaza", t); c = mez(c, tono("melaza", 7.6), paso(0.24, 0.05, gr) * 0.65 * ab); c = mez(c, tono("melaza", 8.4), banda(q, 0.24, 0.16) * 0.50); c = mez(c, tono("melaza", 12.4), banda(q, 0.50, 0.12) * 0.80); L = Lienzo(h - 0.7 * ve, c, 0.0, 20); en = ve > 0.10; L.emi = en * 1.0; L.ecol = tono("brasa", 2.4 + 8.4 * np.clip((ve - 0.10) / 0.8, 0, 1) ** 0.85)
    tam = [4.0, 3.5, 2.3, 2.8, 2.5, 3.0, 1.8, 1.9, 1.7, 1.5, 1.35, 1.6, 1.2, 1.1, 1.0, 1.25, 0.9, 1.0, 0.8, 0.85, 0.75, 0.8, 0.7, 0.75, 0.65, 0.7, 0.6, 0.6]
    for k, (x, y) in enumerate(reparte(317 + s, len(tam), intentos=300)): (crater if k % 4 == 2 else ampolla)(L, x, y, tam[k], k)
    return indices(*nivela(*revela(L, expo=0.95, sombra=0.7, contraluz=0.65), r=9, k=0.5), rampas=["melaza", "cuero", "oxido", "bronce"], dither=0.03, contrast=1.0, sat=1.0)

def MELAZA_F(s=2000):
    """melaza fria: pliegues lentos de jarabe negro con el reflejo azul de la noche"""
    w1, w2 = fbm(321 + s, 3, 3, 2, 0.5), fbm(322 + s, 3, 3, 2, 0.5); v1, v2 = fbm(323 + s, 3, 3, 2, 0.5, X + 7 * w1, Y + 7 * w2), fbm(324 + s, 3, 3, 2, 0.5, X + 7 * w1, Y + 7 * w2); n = perlin(325 + s, 4, 4, X + 6 * v1, Y + 6 * v2); f = fbm(326 + s, 18, 18, 2); pl = np.sin(n * 9.0 + 2.0 * v1); h = 1.5 * n + 0.50 * pl + 0.6 * v2; gx, gy = pendiente(h); q = gx * 0.52 + gy * 0.85; c = tono("melaza", 2.35 + 0.95 * pl + 0.8 * v2 + 0.3 * f); c = mez(c, tono("melaza", 7.0), banda(q, 0.12, 0.13) * 0.42); c = mez(c, tono("cuero", 6.2), banda(q, -0.32, 0.14) * 0.35); az = mez(tono("noche", 7.5), tono("hierro", 7.5), 0.62); c = mez(c, az, paso(0.18, 0.44, q) * 0.62); c = mez(c, mez(tono("noche", 11.0), tono("hierro", 11.4), 0.45), paso(0.46, 0.75, q) * (0.42 + 0.30 * paso(-0.3, 0.4, f))); L = Lienzo(h, c, 0.0, 20)
    for k, (x, y) in enumerate(reparte(327 + s, 15, intentos=200)): R = 0.6 + 1.0 * ((k * 0.618) % 1) ** 2; ix, dx, dy = L.ventana(x, y, R * 1.6); d = np.hypot(dx, dy) / R; m = d < 1; L.h[ix] += 0.45 * R * np.sqrt(np.clip(1 - d * d, 0, 1)) - 0.15 * banda(d, 1.12, 0.16); L.col[ix] = np.where(m[..., None], tono("melaza", 4.6 + 3.4 * (dx * 0.6 + dy * 0.8) / R), L.col[ix]); L.col[ix] = np.where((np.hypot(dx / R + 0.34, dy / R + 0.40) < 0.30)[..., None], tono("noche", 13.6), L.col[ix])
    return indices(*nivela(*revela(L, expo=1.0, sombra=0.4), r=8, k=0.6), rampas=["melaza", "cuero", "noche", "hierro"], dither=0.035, contrast=1.0, sat=0.95)

def AGUA():
    """agua oscura: ondas cortas y tendidas que reflejan la noche, sobre fondo indigo"""
    w1, w2 = fbm(341, 3, 4, 3, 0.5), fbm(342, 3, 4, 3, 0.5); lo = fbm(343, 3, 6, 3, 0.5, X + 5 * w1, Y + 3 * w2); f = fbm(346, 12, 34, 2); luz, som = np.zeros((M, M), F32), np.zeros((M, M), F32); r = azar(344); L = Lienzo(0, 0)
    for k, (x, y) in enumerate(reparte(345, 74, intentos=80)):
        z = (k * 0.618) % 1; l = 3.6 + 8.5 * r.random() ** 1.3; g = 0.42 + 0.50 * z; ix, dx, dy = L.ventana(x, y, l + 1); a = 0.35 + 1.0 * r.random(); fa = r.random() * 6.28; cu = dy - a * np.sin(dx * (0.30 + 0.25 * r.random()) + fa) + a * np.sin(fa) - 0.9 * w1[ix]; b = np.clip(1 - (dx / l) ** 2, 0, 1); e = g * (0.35 + 0.65 * b); q = b ** 0.8 * (0.35 + 0.65 * z)
        luz[ix] = np.maximum(luz[ix], q * np.exp(-(cu / e) ** 2)); som[ix] = np.maximum(som[ix], q * np.exp(-((cu - 1.5 * g - 0.4) / (1.3 * e + 0.25)) ** 2))
    t = 3.3 + 1.2 * lo + 0.35 * f - 1.7 * som * (1 - luz) + 5.6 * luz ** 1.25; c = mez(tono("noche", t), tono("verdin", t * 0.86), 0.20 + 0.14 * w2); br = (luz > 0.90) & (grano(351, 4) > 0.45); c = np.where(br[..., None], tono("noche", 14.2), c); return indices(*nivela(*baja(c), r=7, k=0.7), rampas=["noche", "verdin"], dither=0.04, contrast=1.0, sat=1.0, sharpen=0.2)

def BRASAS():
    """lecho de brasas: carbones apilados, unos con ceniza y otros al rojo, sobre fuego vivo"""
    f = fbm(363, 26, 26, 3, 0.6); f2 = fbm(364, 9, 9, 3, 0.55); g = grano(365); g4 = grano(366, 4); L = Lienzo(-1.6 + 0.3 * f, tono("cuero", 3), 0.0, 6); L.emi[:] = 1; L.ecol = tono("brasa", 9.0 + 2.4 * f2 + 1.6 * f + 0.5 * g4); r = azar(367)
    capas = [(368, 46, 4.0, 1.4, 0.0), (369, 60, 3.2, 1.2, 0.35), (370, 60, 2.3, 0.9, 0.8)]; k = 0
    for se, cu, rb, rv, al in capas:
        for x, y in reparte(se, cu, intentos=120):
            k += 1; R = rb + rv * r.random(); a = r.random() * 6.28; e = 0.66 + 0.3 * r.random(); ix, dx, dy = L.ventana(x, y, R * 1.4); u = dx * np.cos(a) + dy * np.sin(a); v = (-dx * np.sin(a) + dy * np.cos(a)) / e; an = np.arctan2(v, u); fa = r.random(3) * 6.28; Rr = R * (1 + 0.13 * np.sin(2 * an + fa[0]) + 0.10 * np.sin(3 * an + fa[1]) + 0.07 * np.sin(5 * an + fa[2])); d = np.hypot(u, v) / Rr; in_ = (r.random(2) - 0.5) * 0.5; h = np.minimum(np.sqrt(np.clip(1 - d ** 2.6, 0, 1)) * R * 0.55, R * 0.40 + in_[0] * dx + in_[1] * dy) - 1.4 + al + 0.4 * r.random() + 0.14 * f[ix]; m = (d < 1) & (h > L.h[ix]); L.h[ix] = np.where(m, h, L.h[ix])
            cal = r.random(); n = f2[ix] * 0.45 + f[ix] * 0.55; gr = paso(0.24, 0.03, voronoi(380 + k % 7, 14, 14, 1.0, dx + 32, dy + 32)[0]); bo = paso(0.62, 1.0, d); q = (cal * 1.15 - 0.80) + 0.52 * bo * (0.35 + 0.65 * cal) + 0.42 * gr * (0.25 + cal) + 0.34 * n; en = m & (q > 0.14); L.emi[ix] = np.where(m, en * 1.0, L.emi[ix]); L.ecol[ix] = np.where(en[..., None], tono("brasa", 0.8 + 8.0 * np.clip((q - 0.14) / 0.85, 0, 1) ** 0.9 + 0.5 * g4[ix]), L.ecol[ix]); t = 2.6 + 0.9 * f[ix] + 0.6 * g[ix] - 0.8 * gr; ce = paso(0.80, 0.25, d) * paso(-0.20, 0.35, n + 0.3 * (0.5 - cal)) * paso(0.80, 0.30, cal); c = mez(mez(tono("hierro", t), tono("cuero", t + 0.3), 0.4), tono("hueso", 7.8 + 1.2 * f[ix] + 0.7 * g[ix]), ce * 0.85); L.col[ix] = np.where(m[..., None], c, L.col[ix])
    return indices(*nivela(*revela(L, expo=0.95, contraluz=0.28), r=8, k=0.6), rampas=["hierro", "cuero", "hueso", "oxido"], dither=0.03, contrast=1.05, sat=0.95)

TODAS = ["TIERRA", "PASTO", "CENIZA", "AZUCAR", "CEMENTO", "LAJA", "BALDOSA", "MOSAICO", "ALFOMBRA", "ROCA", "MELAZA", "MELAZA_F", "AGUA", "BRASAS"]
if __name__ == "__main__":
    import time
    for n in (sys.argv[1:] or TODAS): t = time.time(); guarda(n, globals()[n]()); print("   %.1fs" % (time.time() - t))
