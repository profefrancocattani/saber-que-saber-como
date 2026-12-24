"""Arte del tablero (HUD) de ZAFRA: panel de chapa de caldera, farol de querosen, fichas, mejoras e iconos de armas.

  python3 tools/tablero.py          -> build/raw/tablero.idx.npz, build/raw/tablero.json y build/hojas/tablero.png
  python3 tools/tablero.py control  -> ademas revisa medidas, anclas, hueco del farol y zonas de lectura

Dos maneras de dibujar conviven aca:
  * Relieve: un mapa de alturas a SS muestras por pixel, iluminado con la misma receta que tools/sculpt/sculpt.hpp
    (luz calida desde arriba a la izquierda, contraluz azul, cielo y piso). Lo usan el panel, el farol y tools/logo.py.
  * Letras: los iconos chicos van pixel por pixel. Cada letra de un dibujo es una rampa y un tono de la paleta.
Las anclas caen en pixel entero para el codigo de src/js/75-hud.js: en la tira de armas x termina en ,5 (ranura de 31),
por eso esos cuadros miden 27 de ancho y su ancla es 13,5."""
import os, sys, json
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE); sys.path.insert(0, HERE)
import palette as P, sprites as S
RAMPA = {n: i * 16 for i, (n, _) in enumerate(P.RAMPS)}
def ix(r, t): return RAMPA[r] + int(np.clip(t, 1 if r == "hierro" else 0, 15))
def rampas(*n, desde=0, hasta=15): return np.array([ix(r, t) for r in n for t in range(max(desde, 1 if r == "hierro" else 0), hasta + 1)])
def lin(h): return P.srgb2lin(P.hx(h))

# ---------- ruido ----------
def _h(a, b, s): a = a.astype(np.uint32); b = b.astype(np.uint32); h = a * np.uint32(374761393) + b * np.uint32(668265263) + np.uint32(s * 974711 + 1274126177); h = (h ^ (h >> np.uint32(13))) * np.uint32(1274126177); h ^= h >> np.uint32(16); return (h & np.uint32(0xffffff)) / float(0x1000000)
def ruido(x, y, fr=1.0, s=0):
    """ruido suave -1..1"""
    x = np.asarray(x) * fr + 512; y = np.asarray(y) * fr + 512; i = np.floor(x).astype(int); j = np.floor(y).astype(int); u = x - i; v = y - j; u = u * u * (3 - 2 * u); v = v * v * (3 - 2 * v)
    return 2 * ((_h(i, j, s) * (1 - u) + _h(i + 1, j, s) * u) * (1 - v) + (_h(i, j + 1, s) * (1 - u) + _h(i + 1, j + 1, s) * u) * v) - 1
def nubes(x, y, fr=1.0, s=0, oct=4): r = 0; a = 1; n = 0; q = [ruido(x, y, fr * 2 ** k, s + k * 7) * 0.55 ** k for k in range(oct)]; return sum(q) / sum(0.55 ** k for k in range(oct))
def paso(a, b, x): t = np.clip((x - a) / (b - a), 0, 1); return t * t * (3 - 2 * t)
def mezcla(a, b, t): t = np.asarray(t)[..., None] if np.ndim(t) else t; return np.asarray(a) * (1 - t) + np.asarray(b) * t

# ---------- relieve iluminado ----------
C_LUZ = np.array([1.55, 1.42, 1.18]); C_BORDE = np.array([0.34, 0.46, 0.95]); C_CIELO = np.array([0.36, 0.38, 0.52]); C_PISO = np.array([0.24, 0.15, 0.11])
class Relieve:
    """alturas en pixeles finales; x a la derecha, y hacia abajo, z hacia quien mira"""
    def __init__(s, w, h, ss=6):
        s.w, s.h, s.ss = w, h, ss; Y, X = np.mgrid[0:h * ss, 0:w * ss]; s.X = (X + 0.5) / ss; s.Y = (Y + 0.5) / ss; f = X.shape; s.z = np.full(f, -50.0); s.col = np.zeros(f + (3,)); s.spec = np.zeros(f); s.gloss = np.full(f, 12.0); s.metal = np.zeros(f); s.emit = np.zeros(f); s.id = np.zeros(f, int)
    def pon(s, z, m, col, spec=0.15, gloss=12, metal=0.0, emit=0.0, id=0):
        g = m & (z > s.z); s.z[g] = z[g]
        for a, v in ((s.spec, spec), (s.gloss, gloss), (s.metal, metal), (s.emit, emit), (s.id, id)): a[g] = v[g] if np.ndim(v) else v
        col = np.asarray(col); s.col[g] = col[g] if col.ndim == 3 else col; return g
    def tine(s, m, col, k=1.0, metal=None, spec=None):
        """cambia el material donde m, sin cambiar la forma"""
        k = np.where(m, k, 0.0); s.col = s.col * (1 - k[..., None]) + np.asarray(col) * k[..., None]
        if metal is not None: s.metal = s.metal * (1 - k) + metal * k
        if spec is not None: s.spec = s.spec * (1 - k) + spec * k
    def luz(s, focos=(), exp=1.0, borde=0.9, suelo=-50.0, sombra=14.0, dir=None):
        LUZ = np.array([-0.28, 0.80, 0.58] if dir is None else dir, float); LUZ = LUZ / np.linalg.norm(LUZ); ss = s.ss; z = np.where(s.z < -40, suelo, s.z) if suelo > -40 else s.z; m = s.z > -40; zz = np.where(m, z, np.nan)
        def dif(eje):
            a = np.roll(zz, -1, eje); b = np.roll(zz, 1, eje); d = np.where(np.isnan(a), np.where(np.isnan(b), 0, zz - b), np.where(np.isnan(b), a - zz, (a - b) * 0.5)); return np.clip(np.nan_to_num(d) * ss, -6, 6)
        nx, ny = -dif(1), dif(0); l = np.sqrt(nx * nx + ny * ny + 1); n = np.stack([nx / l, ny / l, 1 / l], -1)
        # sombra arrojada: camina por el mapa de alturas hacia la luz
        sh = np.ones(z.shape); base = np.where(m, z, -50)
        for t in np.linspace(0.5, sombra, 22):
            dx = int(round(LUZ[0] * t * ss)); dy = int(round(-LUZ[1] * t * ss)); q = np.full(z.shape, -50.0); H, W = z.shape; y0, y1 = max(0, -dy), min(H, H - dy); x0, x1 = max(0, -dx), min(W, W - dx)
            if y1 <= y0 or x1 <= x0: continue
            q[y0:y1, x0:x1] = base[y0 + dy:y1 + dy, x0 + dx:x1 + dx]; sh = np.minimum(sh, np.clip(1 - (q - (z + LUZ[2] * t) - 0.05) * 2.2 / (0.4 + t * 0.12), 0, 1))
        # rincones oscuros: compara con el promedio de alrededor
        ao = np.ones(z.shape)
        for r in (0.8, 2.2):
            k = max(1, int(r * ss)); b = np.where(m, z, np.minimum(z.min() if suelo > -40 else -2.0, -2.0)); b = np.maximum(b, z - 4); b = np.minimum(b, z + 4); c = _caja(b, k); ao = ao * np.clip(1 - np.maximum(c - z, 0) * 0.55 / r ** 0.5, 0.25, 1)
        ndl = np.clip(n @ LUZ, 0, 1); hv = LUZ + np.array([0, 0, 1.0]); hv /= np.linalg.norm(hv); sp = np.clip(n @ hv, 0, 1) ** s.gloss * s.spec * (s.gloss + 6) * 0.045
        rl = np.array([-0.85, 0.42, -0.5]); rr = np.array([0.85, 0.42, -0.5]); rl /= np.linalg.norm(rl); rr /= np.linalg.norm(rr); fr = (1 - n[..., 2]) ** 2
        L = C_LUZ * (ndl * sh)[..., None]; amb = mezcla(C_PISO, C_CIELO, n[..., 1] * 0.5 + 0.5) * ao[..., None]; rim = C_BORDE * (borde * (np.clip(n @ rl, 0, 1) + np.clip(n @ rr, 0, 1)) * (0.35 + 0.65 * fr) * (0.35 + 0.65 * ao))[..., None]
        c = s.col * (L + amb + rim); sc3 = mezcla(np.ones(3), s.col * 2.2, s.metal); c += sc3 * C_LUZ * (sp * sh * (ndl > 0))[..., None]
        rf = np.stack([2 * n[..., 2] * n[..., 0], 2 * n[..., 2] * n[..., 1]], -1); ev = paso(-0.3, 0.9, rf[..., 1]) * 0.8 + 0.25 * paso(0.2, 0.35, np.sin(rf[..., 1] * 9 + rf[..., 0] * 3)); c += s.col * np.array([0.9, 0.95, 1.1]) * (ev * s.metal * 0.75 * ao)[..., None]
        for (x, y, h, color, rad, fza) in focos:
            d = np.stack([x - s.X, -(y - s.Y), h - z], -1); D = np.linalg.norm(d, axis=-1); a = np.clip(1 - D / rad, 0, 1) ** 2; nd = np.clip((n * d).sum(-1) / np.maximum(D, 1e-3), 0, 1); c += s.col * np.asarray(color) * (fza * a * (0.25 + 0.75 * nd))[..., None]
        c = c * exp; c = c * (1 - s.emit[..., None]) + s.col * s.emit[..., None]; c = np.clip(c, 0, None); c = np.minimum(c / (1 + c * 0.18), 1); s.rgb = np.where(m[..., None], c, 0); s.n = n; return s
    def baja(s):
        """promedia a un pixel final: devuelve rgb uint8, alfa 0..1 y emision 0..255"""
        ss = s.ss; m = (s.z > -40).astype(float); f = lambda a: a.reshape(s.h, ss, s.w, ss, -1).mean((1, 3)); A = f(m[..., None])[..., 0]; C = f(s.rgb * m[..., None]) / np.maximum(A, 1e-6)[..., None]; E = f((s.emit * m)[..., None])[..., 0] / np.maximum(A, 1e-6)
        return np.clip(np.round(P.lin2srgb(C)), 0, 255).astype(np.uint8), A, np.clip(E * 255, 0, 255).astype(np.uint8)
    def ids(s): c = s.ss // 2; return s.id[c::s.ss, c::s.ss]
def _caja(a, k):
    """promedio en ventana de 2k+1"""
    for e in (0, 1): p = np.pad(a, [(k + 1, k) if i == e else (0, 0) for i in (0, 1)], mode="edge"); c = np.cumsum(p, e); n = a.shape[e]; a = (np.take(c, np.arange(2 * k + 1, 2 * k + 1 + n), e) - np.take(c, np.arange(0, n), e)) / (2 * k + 1)
    return a
def a_paleta(rgb, alfa, emit=None, normal=None, corte=0.5, **q):
    idx = S.quantize(rgb, emit, alpha=alfa, **({"normal": normal} if normal is not None else {}), **q); idx[alfa < corte] = 0; return idx

# ---------- piezas del relieve ----------
def tubo(R, p0, p1, r, z0=0.0, r1=None):
    """cilindro acostado entre dos puntos: devuelve (altura, mascara, a lo largo, a lo ancho)"""
    p0 = np.array(p0, float); p1 = np.array(p1, float); d = p1 - p0; L = np.linalg.norm(d); d /= L; a = (R.X - p0[0]) * d[0] + (R.Y - p0[1]) * d[1]; b = (R.X - p0[0]) * -d[1] + (R.Y - p0[1]) * d[0]; rr = r if r1 is None else r + (r1 - r) * np.clip(a / L, 0, 1); q = rr * rr - b * b; return z0 + np.sqrt(np.maximum(q, 0)), (q > 0) & (a >= 0) & (a <= L), a, b
def cupula(R, x, y, r, alto=None, z0=0.0): d2 = (R.X - x) ** 2 + (R.Y - y) ** 2; k = (alto or r) / r; return z0 + k * np.sqrt(np.maximum(r * r - d2, 0)), d2 < r * r
def torno(R, eje, perfil, z0=0.0, aplasta=1.0, X=None, Y=None):
    """superficie de revolucion de eje vertical. perfil: lista de (y, medio ancho). X, Y: coordenadas ya deformadas (abollado, torcido)"""
    X = R.X if X is None else X; Y = R.Y if Y is None else Y
    ys = np.array([p[0] for p in perfil], float); ws = np.array([p[1] for p in perfil], float); w = np.interp(Y, ys, ws); q = w * w - (X - eje) ** 2; return z0 + aplasta * np.sqrt(np.maximum(q, 0)), (q > 0) & (Y >= ys[0]) & (Y <= ys[-1])
def contornea(idx, color, diag=False, huecos=True):
    """borde oscuro de 1 px. Con huecos=False solo bordea por fuera y deja limpios los agujeros cerrados"""
    a = np.pad(idx > 0, 1); v = a[:-2, 1:-1] | a[2:, 1:-1] | a[1:-1, :-2] | a[1:-1, 2:]
    if diag: v = v | a[:-2, :-2] | a[:-2, 2:] | a[2:, :-2] | a[2:, 2:]
    if not huecos:
        f = np.zeros_like(a); f[0] = f[-1] = f[:, 0] = f[:, -1] = True; n = -1
        while f.sum() != n: n = f.sum(); f[1:] |= f[:-1]; f[:-1] |= f[1:]; f[:, 1:] |= f[:, :-1]; f[:, :-1] |= f[:, 1:]; f &= ~a
        v = v & f[1:-1, 1:-1]
    o = idx.copy(); o[(idx == 0) & v] = color; return o

# ---------- panel ----------
AN, AL = 220, 36; CAMPOS = dict(vida=(4, 55), farol=(60, 90), peto=(95, 143), municion=(149, 216)); FILAS = (4, 32); JUNTAS = (57.5, 92.5, 146.0)
# remaches: tonos de hierro, luz arriba a la izquierda. '.' no toca
REM4 = [".97.", "9d84", "7853", ".21."]; REM3 = ["bc7", "a84", "421"]; REM2 = ["b7", "63"]
def clava(idx, dib, x, y, r="hierro", d=0):
    for j, f in enumerate(dib):
        for i, c in enumerate(f):
            if c != "." and 0 <= y + j < idx.shape[0] and 0 <= x + i < idx.shape[1] and idx[y + j, x + i]: idx[y + j, x + i] = ix(r, max(1, int(c, 16) + d))
def panel():
    W, H = AN, AL; R = Relieve(W, H); X, Y = R.X, R.Y
    # contorno cortado a machete: tramos rectos con escalones, esquinas voladas de un golpe
    def borde(v, pts): a = np.array(pts, float); return np.interp(v, a[:, 0], a[:, 1])
    arr = borde(X, [(0, 7.4), (6.2, 0.5), (22, 0.05), (22.4, 1.05), (31, 0.7), (31.4, 0.1), (47, 0.05), (47.5, 1.1), (62, 0.3), (88, 0.05), (89, 0.1), (109, 0.1), (109.4, 1.05), (118, 0.9), (131, 0.1), (131.5, 1.95), (133.5, 0.9), (134, 0.1), (164, 0.05), (164.4, 1.05), (177, 0.8), (177.4, 0.1), (199, 0.1), (199.5, 1.05), (203, 0.1), (213.4, 0.4), (220, 7.8)])
    aba = borde(X, [(0, 29.8), (5.4, 35.9), (18, 35.95), (18.4, 35.0), (33, 35.0), (33.4, 35.95), (66, 35.95), (66.4, 35.05), (74, 35.05), (74.4, 35.95), (104, 35.6), (105, 35.95), (139, 35.95), (139.4, 35.05), (152, 35.05), (152.4, 35.95), (191, 35.95), (191.4, 35.05), (204, 35.05), (204.4, 35.95), (214.6, 35.9), (220, 29.4)])
    izq = borde(Y, [(0, 0.05), (12, 0.05), (12.4, 1.05), (19, 1.05), (19.4, 0.05), (36, 0.05)]); der = borde(Y, [(0, W - 0.05), (14.4, W - 0.05), (15, W - 1.05), (17.2, W - 1.05), (17.6, W - 0.05), (36, W - 0.05)])
    d = np.minimum(np.minimum(Y - arr, aba - Y) * 0.75, np.minimum(X - izq, der - X)); m = d > 0
    z = 2.2 + 0.9 * np.sqrt(np.clip(1 - (1 - np.clip(d / 1.2, 0, 1)) ** 2, 0, 1)) + 0.20 * nubes(X, Y, 0.16, 3) + 0.05 * nubes(X, Y, 0.9, 9)
    for (a, b) in CAMPOS.values():   # campos hundidos con labio biselado
        q = np.maximum(np.maximum(a - X, X - (b + 1)), np.maximum(FILAS[0] - Y, Y - (FILAS[1] + 1))); z -= 2.0 * paso(0.95, 0.0, q)
    n = nubes(X, Y, 0.22, 21); R.pon(z, m, mezcla(lin("#15161d"), lin("#2c2e38"), paso(-0.5, 0.7, n + 0.35 * nubes(X, Y, 0.9, 5))), spec=0.30, gloss=14, metal=0.30)
    ox = paso(0.14, 0.42, nubes(X, Y, 0.17, 44) + 0.25 * nubes(X, Y, 0.8, 45)); R.tine(m & (ox > 0), mezcla(lin("#220d0a"), lin("#4a1d0e"), paso(-0.4, 0.5, nubes(X, Y, 0.7, 46))), ox * 0.7, metal=0.0, spec=0.03)
    for c, an in zip(JUNTAS, (2.0, 2.0, 2.5)):   # flejes de las juntas, mas negros hacia abajo
        q = np.abs(X - c - 0.5); f = (q < an) & (Y > 3) & m; R.pon(3.0 + 0.55 * np.sqrt(np.clip(1 - (q / an) ** 4, 0, 1)) + 0.05 * nubes(X, Y, 0.5, 61), f, mezcla(lin("#2b2d37"), lin("#16171e"), paso(6, 30, Y + 5 * nubes(X, Y, 0.3, 62))), spec=0.35, gloss=18, metal=0.35)
    # filete de bronce: media cana gastada que sigue el borde de arriba. Desgaste, verdin y un machetazo puestos a mano
    def mancha(lista, fr, sem): return np.max([paso(1.0, 0.45, np.abs(X - c) / l + 0.55 * nubes(X, Y, fr, sem)) for c, l in lista], 0)
    yc = arr + 1.45; rr = 1.45; b = Y - yc; f = (np.abs(b) < rr) & m & (X > 5.6) & (X < W - 5.8); pul = mancha([(17, 9), (39, 7), (101, 8), (127, 5), (153, 9), (187, 10), (209, 5)], 0.3, 74)
    R.pon(3.0 + 0.95 * np.sqrt(np.clip(rr * rr - b * b, 0, None)) + 0.05 * nubes(X, Y, 0.45, 73), f, mezcla(lin("#5c4012"), lin("#a07420"), pul), spec=0.65, gloss=24, metal=0.85)
    gas = mancha([(46.5, 4), (117, 6), (171, 5)], 0.5, 82); R.tine(f, lin("#24252d"), gas * 0.92, metal=0.25, spec=0.2)
    ver = mancha([(9, 4), (55, 5), (94, 4), (111, 4), (147, 5), (176, 3), (201, 4)], 0.5, 92) * (0.75 + 0.5 * (b > -0.2)); ver = np.clip(ver, 0, 1); R.tine(f, mezcla(lin("#174f48"), lin("#4aa088"), paso(-0.3, 0.6, nubes(X, Y, 0.7, 93))), ver * 0.92, metal=0.0, spec=0.06)
    # chorreaduras de verdin, y hollin del farol y del uso
    for x, y, l, k in [(57.4, 3.4, 4, .8), (59.4, 11.6, 6, .8), (92.4, 21.4, 6, .7), (147.6, 3.4, 4, .7), (145.4, 11.4, 6, .75), (2.2, 13.6, 6, .6), (W - 1.6, 27.0, 4, .6)]:
        q = (np.abs(X - x) < 0.62) & (Y > y) & (Y < y + l) & m; R.tine(q, lin("#2f7d6d"), k * paso(y + l, y + l * 0.3, Y), metal=0.0, spec=0.05)
    ho = np.clip(np.exp(-((X - 75.5) / 13.0) ** 2) * paso(20, 0, Y) * (0.8 + 0.5 * nubes(X, Y, 0.35, 33)), 0, 0.85); R.tine(m, lin("#050409"), ho, spec=0.05)
    R.luz(exp=1.0, borde=0.40, sombra=7.0); rgb, al, _ = R.baja()
    idx = a_paleta(rgb, al, normal=np.concatenate([rampas("hierro"), rampas("bronce", desde=1), rampas("verdin", desde=2, hasta=12), rampas("oxido", desde=2, hasta=7)]), dither=0.0, sharpen=0.35, contrast=1.12, sat=1.05)
    # fondo de los campos: liso, tonos 1 a 3, mas oscuro contra el labio de arriba y la izquierda. Esquinas de afuera chanfleadas
    yy, xx = np.mgrid[0:H, 0:W]; f0, f1 = FILAS
    for k, (a, b) in CAMPOS.items():
        t = 1.35 + 1.15 * ((yy - f0) / (f1 - f0)) + 0.5 * nubes(xx, yy * 1.6, 0.05, 130 + a); t = np.where((yy <= f0 + 1) | (xx <= a), 1, np.clip(np.round(t), 1, 3)).astype(int); g = (xx >= a) & (xx <= b) & (yy >= f0) & (yy <= f1)
        if k == "vida": g &= (xx - a) + np.minimum(yy - f0, f1 - yy) >= 2
        if k == "municion": g &= (b - xx) + np.minimum(yy - f0, f1 - yy) >= 2
        if k == "farol": t = np.minimum(t, 2)
        idx[g] = (RAMPA["hierro"] + t)[g]
    # filo vivo en los cortes de las esquinas de arriba
    for y in range(10):
        for x in list(range(0, 9)) + list(range(W - 9, W)):
            if idx[y, x] and (y == 0 or not idx[y - 1, x]) and (x == 0 or x == W - 1 or not idx[y, x - 1] or not idx[y, x + 1]): idx[y, x] = ix("hierro", 11 if x < 20 else 9)
    # remaches por encima de todo, lejos de numeros y palabras
    for c in (56, 91, 144): clava(idx, REM4, c, 7); clava(idx, REM4, c, 18)
    for y in (9, 23): clava(idx, REM3, 0, y); clava(idx, REM3, W - 3, y, d=-1)
    for x in (10, 25, 40, 57, 70, 80, 92, 104, 119, 134, 146, 160, 175, 190, 205): clava(idx, REM2, x, 33)
    return idx

# ---------- farol de querosen ----------
# 28 x 46, eje entre las columnas 13 y 14, ancla (14, 46). El codigo dibuja la llama desde la fila 37 hacia arriba.
FW, FH, EJE = 28, 46, 14.0; HUECO = (6, 21, 21, 37)   # columnas y filas del hueco que tiene que quedar libre
def farol(n):
    R = Relieve(FW, FH, 8); X, Y = R.X, R.Y; suc = [0.0, 0.10, 0.45, 0.66, 0.97][n]; bri = [1.0, 0.75, 0.5, 0.35, 0.12][n]
    bronce = mezcla(lin("#6e4a10"), lin("#c9962a"), paso(-0.6, 0.5, nubes(X, Y, 0.35, 5))); hierro = lin("#3c3f4a")
    def laton(k=1.0): return dict(col=bronce * k, spec=1.1 * bri + 0.1, gloss=30, metal=0.95 * (0.35 + 0.65 * bri))
    # tapa: en los estados 3 y 4 esta torcida y hundida de un lado
    gi = [0, 0, 0, 0.16, -0.24][n]; dx = [0, 0, 0, 0.9, -1.6][n]; dy = [0, 0, 0, 0.7, 2.0][n]; Xt = (X - EJE - dx) * np.cos(gi) + (Y - 12 - dy) * np.sin(gi) + EJE; Yt = -(X - EJE - dx) * np.sin(gi) + (Y - 12 - dy) * np.cos(gi) + 12
    # asa: alambre en arco con manguito de madera
    ax, by, cx, cy = [(11.4, 13.6, 14.0, 15.6), (11.4, 13.6, 14.0, 15.6), (11.4, 13.4, 14.0, 15.6), (11.2, 12.0, 14.9, 15.8), (11.0, 5.2, 14.4, 16.2)][n]
    e = np.hypot((X - cx) / ax, (Y - cy) / by); da = (e - 1) / np.maximum(np.hypot((X - cx) / ax ** 2, (Y - cy) / by ** 2) / np.maximum(e, 1e-6), 1e-6); ma = (np.abs(da) < 0.78) & (Y < cy + 0.6); R.pon(-3.0 + np.sqrt(np.maximum(0.78 ** 2 - da ** 2, 0)), ma, hierro * 1.25, spec=0.9 * bri + 0.15, gloss=26, metal=0.6)
    if n < 4: ty = cy - by; z, m, a, b = tubo(R, (cx - 4.2, ty + 0.35), (cx + 4.2, ty + 0.35 + [0, 0, 0, 0.9, 0][n]), 1.45, -2.4); R.pon(z, m, mezcla(lin("#4a2616"), lin("#8a5230"), paso(-0.5, 0.5, nubes(X, Y * 3, 0.5, 8))), spec=0.35, gloss=14, id=2)
    # caños laterales, del tanque a la tapa
    for x, sg in ((2.5, 1), (25.5, -1)):
        z, m, _, _ = tubo(R, (x, 41.6), (x, 17.4), 1.42, -0.6); R.pon(z, m, **laton(0.92)); z, m, _, _ = tubo(R, (x, 17.6), (x + sg * 6.2, 13.2), 1.42, -0.6); R.pon(z, m, **laton(0.92)); z, m = cupula(R, x, 17.5, 1.42, 1.42, -0.6); R.pon(z, m, **laton(0.92))
        z, m = cupula(R, x, 24.0, 1.75, 1.5, 0.2); m &= np.abs(Y - 24.0) < 0.6; R.pon(z, m, **laton(1.1)); z, m = cupula(R, x, 34.0, 1.75, 1.5, 0.2); m &= np.abs(Y - 34.0) < 0.6; R.pon(z, m, **laton(1.1))
    # cuello con respiraderos, tapa, perilla y aro de arriba
    z, m = torno(R, EJE, [(12.0, 5.6), (17.6, 6.3)], 0, 0.8); R.pon(z, m, **laton(0.85)); hol = np.min([np.hypot((X - x) / 0.95, (Y - 15.1) / 1.05) for x in (10.0, 14.0, 18.0)], 0) < 1; R.tine(m & hol, lin("#050308"), 1.0, metal=0.0, spec=0.0)
    z, m = torno(R, EJE, [(7.2, 1.3), (7.9, 3.2), (9.6, 6.2), (11.0, 7.9), (11.9, 8.7), (12.9, 8.4), (13.3, 7.4)], 1.2, 0.8, Xt, Yt); R.pon(z, m, **laton())
    z, m = cupula(R, EJE + dx + 5.4 * np.sin(gi), 12 + dy - 5.4 * np.cos(gi), 1.45, 1.45, 3.0); R.pon(z, m, **laton(1.1))
    z, m = torno(R, EJE, [(17.0, 8.6), (17.5, 9.8), (18.4, 10.0), (19.05, 9.3)], 1.0, 0.8); R.pon(z, m, **laton())
    # tanque, aro del quemador, tapon de carga y perilla de la mecha
    z, m = torno(R, EJE, [(38.0, 8.6), (38.4, 9.3), (39.2, 9.3), (39.6, 8.4), (39.9, 9.4), (40.5, 11.7), (41.4, 12.6), (43.4, 12.95), (44.4, 12.6), (45.0, 11.6)], 0, 0.75); R.pon(z, m, **laton())
    z, m = torno(R, EJE, [(41.7, 13.0), (42.5, 13.0)], 0.25, 0.75); R.pon(z, m, **laton(1.15))
    z, m = cupula(R, 21.0, 40.2, 1.7, 1.4, 5.0); R.pon(z, m, **laton(1.05))
    if n >= 3: q = np.hypot((X - 7.2) / 3.0, (Y - 42.9) / 1.5); R.z -= 1.1 * paso(1, 0.2, q) * (R.z > -40)
    # hollin: sube por la tapa y los caños; en el 4 lo cubre todo
    ho = suc * np.clip(0.55 + 0.9 * nubes(X, Y, 0.28, 40 + n) + 0.55 * paso(24, 8, Y), 0, 1); ho = np.maximum(ho, suc * 0.86) if n == 4 else ho; R.tine(R.z > -40, lin("#08070b"), ho, spec=0.04, metal=0.1)
    if n in (2, 3): ve = paso(0.18, 0.4, nubes(X, Y, 0.4, 70)) * 0.7; R.tine((R.z > -40) & (Y > 16), lin("#2f7d6d"), ve, metal=0.0, spec=0.05)
    R.luz(exp=[0.95, 0.92, 0.88, 0.82, 0.80][n], borde=0.5, sombra=5.0, dir=(-0.62, 0.60, 0.55)); rgb, al, _ = R.baja(); q = dict(dither=0.0, sharpen=0.35, contrast=1.14, sat=1.1)
    idx = a_paleta(rgb, al, normal=np.concatenate([rampas("bronce"), rampas("hierro", hasta=[13, 13, 11, 9, 7][n]), rampas("melaza", hasta=9)] + ([rampas("verdin", hasta=10)] if n in (2, 3) else [])), **q); g = R.ids() == 2; idx[g] = a_paleta(rgb, al, normal=rampas("cuero"), **q)[g]
    vidrio(idx, n); return contornea(idx, ix("melaza", 0), huecos=False)
def traza(idx, pts, r="noche"):
    for x, y, t in pts: idx[y, x] = ix(r, t)
def vidrio(idx, n):
    """globo de vidrio y sus daños, pixel por pixel. Interior: noche 1 a 3"""
    izq = dict(zip(range(21, 38), (6, 9, 12, 14, 15, 14, 12, 10, 9, 8, 7, 6, 6, 5, 5, 5, 4))); der = dict(zip(range(21, 38), (4, 4, 5, 5, 5, 5, 6, 7, 9, 10, 10, 9, 8, 7, 6, 5, 4))); ap = [0, 1, 4, 5, 6][n]
    for y in range(19, 38):
        a = {19: 7, 20: 6}.get(y, 5); b = FW - 1 - a
        for x in range(4, 24):
            if x < a or x > b: idx[y, x] = ix("hierro", 1)
            elif x == a: idx[y, x] = ix("noche", max(2, {19: 4, 20: 5}.get(y) or izq[y] - ap))
            elif x == b: idx[y, x] = ix("noche", max(2, {19: 3, 20: 4}.get(y) or der[y] - ap // 2))
            else: idx[y, x] = ix("noche", 1 if y < 25 or n == 4 else 2)
    if n < 2:
        for y in range(23, 33): idx[y, 7] = ix("noche", 3)      # reflejo tenue por dentro del vidrio
        for y in range(29, 35): idx[y, 20] = ix("noche", 3)
    if n in (1, 2): traza(idx, [(22, 22, 15), (21, 23, 15), (20, 24, 14), (20, 25, 12), (19, 26, 15), (20, 27, 13), (20, 28, 12), (19, 29, 12), (19, 30, 9), (19, 23, 9), (21, 29, 10), (22, 30, 14)])
    if n in (2, 3): traza(idx, [(5, 35, 15), (6, 34, 14), (7, 33, 13), (7, 32, 12), (8, 31, 15), (7, 30, 13), (7, 29, 12), (6, 28, 13), (5, 27, 15), (8, 34, 9), (8, 29, 8)])
    if n == 3:   # falta el vidrio de la esquina de arriba a la derecha
        for y, a in zip(range(19, 29), (18, 19, 19, 20, 20, 21, 20, 21, 21, 22)):
            for x in range(a, 24): idx[y, x] = ix("hierro", 1)
        traza(idx, [(17, 19, 13), (18, 20, 15), (18, 21, 12), (19, 22, 15), (19, 23, 13), (20, 24, 15), (19, 25, 13), (20, 26, 15), (20, 27, 12), (21, 28, 15), (22, 29, 14)])
    if n == 4:   # solo quedan astillas, la mecha quemada y un hilo de humo
        for y in range(19, 38):
            for x in range(4, 24): idx[y, x] = ix("noche" if 6 <= x <= 21 else "hierro", 1)
        for filo, dentro in (([(5, 30), (6, 32), (7, 33), (8, 35), (9, 37)], [(5, y) for y in range(31, 38)] + [(6, y) for y in range(33, 38)] + [(7, y) for y in range(34, 38)] + [(8, 36), (8, 37)]), ([(22, 33), (21, 34), (20, 34), (19, 36), (18, 37)], [(22, y) for y in range(34, 38)] + [(21, y) for y in range(35, 38)] + [(20, 35), (20, 36), (20, 37), (19, 37)]), ([(6, 23), (7, 21), (8, 20)], [(6, 20), (6, 21), (6, 22), (7, 19), (7, 20), (8, 19)])):
            traza(idx, [(x, y, 3) for x, y in dentro]); traza(idx, [(x, y, 9 + (x * y) % 4) for x, y in filo])
        traza(idx, [(13, 37, 4), (14, 37, 3), (13, 36, 3), (14, 36, 2), (13, 35, 6)], "hierro"); traza(idx, [(14, 33, 4), (14, 32, 4), (13, 31, 4), (13, 30, 3), (13, 29, 3), (14, 28, 3), (14, 27, 2), (15, 26, 2)], "ceniza")
    if n >= 2:   # hollin pegado arriba del vidrio
        for y in range(19, 26):
            for x in range(5, 23):
                if 1 <= int(idx[y, x]) - RAMPA["noche"] <= 5 and nubes(np.array([x * 1.0]), np.array([y * 1.0]), 0.45, 200)[0] + (24 - y) * 0.16 > 0.25: idx[y, x] = ix("hierro", 1)
    # mirilla del quemador: ahi titila la luz del mate cebado (columnas 13 y 14, fila 39)
    traza(idx, [(12, 39, 3), (13, 39, 1), (14, 39, 1), (15, 39, 3)], "hierro")

# ---------- iconos pixel por pixel ----------
# cada letra es rampa + tono en hexadecimal; '.' = transparente. El borde oscuro de 1 px lo agrega contornea()
CORTAS = dict(hi="hierro", hu="hueso", ba="bagazo", cu="cuero", la="ladrillo", ox="oxido", sa="sangre", me="melaza", br="bronce", ve="verdin", ca="canaveral", no="noche", ce="ceniza", fu="brasa", lu="luzmala")
def dibujo(filas, tintas):
    c = {".": 0}; [c.__setitem__(p[0], ix(CORTAS[p[2:4]], int(p[4:], 16))) for p in tintas.split()]; w = max(map(len, filas)); return np.array([[c[q] for q in f.ljust(w, ".")] for f in filas], np.uint8)
CHICOS = {
 "h_ficha_cobre": (["...LLLLO...", ".LLOkOkOoo.", ".LkkkOkkko.", "LOOkkkkkood", "LkkkLOokkkd", "OOOkO.dkood", "OkkkoddkkkD", "OookkkkkodD", ".okkkokkkD.", ".oookokddD.", "...ddddD..."],
   "L=oxf O=oxd o=oxb d=ox9 D=ox6 k=ox1"),
 "h_ficha_hueso": (["WWWWWWWWWWb", "WybbkbkbbyB", "WbkbkbkbkbB", "WbbbbbbbbbB", "WbbkkkkkbbB", "WbkwKKKwkbB", "WkwwKWKwwkB", "WbkwKKKwkbB", "WbbkkkkkbbB", "WybbbbbbbyB", "bBBBBBBBBBD"],
   "W=huf w=huf b=hud B=hu9 D=hu6 k=hu4 K=hu0 y=brb"),
 "h_ficha_verdin": ([".....M.....", "....MVv....", "....MVv....", "...MVkVv...", "...MkykV...", "..MVkykVv..", "..MkyYykV..", ".MVkyYykVv.", ".MVkkykkVv.", "MVVVVVVVVVv", "vvvvvvvvvvd"],
   "M=vef V=vec v=ve9 d=ve6 k=ve2 y=brb Y=brf"),
 "h_mate": (["........wYy", ".......w...", "......gY...", ".wGGgGwg...", "wWWWWWgg...", ".LLbbbBd...", "LLbbbbBBd..", "LkbkbkBkd..", "bbkbkbkBD..", ".bbbBBBD...", "..wggghh..."],
   "w=hie W=hif g=hia h=hi7 G=cae Y=bre y=bra L=bad b=bab B=ba8 d=ba6 D=ba4 k=ba3"),
 "h_poncho": (["..o.....c..", ".....o.....", "...CCwwCc..", ".CCCCWwCCwo", "CCCCcWwCcwO", "kkkkkkkkkkk", "oCCCcWwCcwo", ".CCCcWwCcwO", "kkkkkkkkkkk", "oCCccWwccwO", ".cddcwwddo."],
   "C=ceb c=ce9 d=ce7 w=cee W=huf k=ce2 o=fub O=fu8"),
 "h_botas": ([".rRRR.rRRR.", ".RkkS.RkkS.", ".LGGg.LGGg.", ".LGGg.LGGg.", ".LGGg.LGGg.", ".LGGg.LGGg.", ".GGgg.GGgg.", "GWGGgGWGGg.", "WWGGgWWGGg.", "GGGggGGGgg.", "yyyyYyyyyY."],
   "r=sae R=sac S=sa9 k=ca1 L=caa G=ca7 g=ca4 W=huf y=brb Y=br7"),
}
ARMAS = [
 ([".....sssbe...............", "...ssbbbe................", "..sbbbd..................", ".ebbbd...................", ".ebbbdd..................", ".ebbbbbddd...............", ".ebbbbbbbbdddd...........", "..ebbbbrrbbbbbddd.C......", "..eebbbbrbbbbbbbbdCHHyhy.", "....eeebbbbbbbbbbdChhyhyh", ".......eeeeeeeeee.Cggygyg"],
  "s=hif b=hid d=hi8 e=huf r=ox9 C=bra H=cud h=cua g=cu6 y=bae"),
 ([".p.................gg.ww.", "bhhhoOohhhhhhgggggggghw..", "BHHHoOoHHHHHHGIIIIlgHh...", "bhhhoOohhhhhhGddddlGghv..", ".DDD...DDDDDhGllllLGgVWv.", "............hGddddlGhVWWv", ".............gggggghdvWWv", "..............y..t.y.vWWv", "..............y..t.y.vVWW", "...............yyyy...vWv", "......................vv."],
  "p=hi9 b=nob B=nod h=hi9 H=hic o=oxb O=oxe D=hi6 g=hi8 G=hi6 l=hic L=hid I=hif w=hif d=hi5 t=hi8 y=bra v=huc V=hud W=huf"),
 (["LL.......................", "YYLL............w........", "kkYyL...........gw.......", "kkkYyyLyhhhhyhhhygw......", "kkkYyyyYHHHHYHHHYggrrr...", "KkkYyyyyddddddddyyRrrrrrL", "KKkYyyyrrrrrrrrrRRccRrryY", "KKkYYy..RRRRRRRRR.yRcyyRY", "KKYY..........y.t.yRRRRRY", "YYY............yyy..RRRRy", "y........................"],
  "L=brf Y=bra y=brd k=me1 K=me4 h=hi9 H=hid d=hi5 g=hib w=hif r=cud R=cu9 c=bae t=hi8"),
 ([".....oOo...LLLL..........", ".....OoOo.LWWWRY.........", "....HHHHH.YWWRWY..oOOo...", ".....Hhh..kYwwyk.oo..Ogg.", "fF.yyyHhgLLgkkLgLL.h.o..b", "FwwYyyHhgYYgYYYgYYhh.g..b", "FwwYyyhhgYYgYYYgYYhh....b", "fF.yyyhhgyygyyygyy.h.g.gB", "......ohgddgdddgdd..oggG.", ".......oooo..gBBb........", ".............g.BBb......."],
  "o=ox9 O=oxe H=hib h=hi7 Y=brb y=br8 d=br5 L=bre W=huf w=hud R=sac g=hid G=hi9 F=fud f=fua b=cu9 B=cu8 k=me1"),
 (["........hhhhhh...........", "........WjOjjJ...........", "........WOjjOJ...........", "cC......WjjOjJrr.........", "OCCCo.gCyyyyyyRrgCCCCgg..", "FFCCCCgCVCCCCCCCgCVCCgCbB", "FFccccgccccvccccgccccgcbB", "FFdddcgcvcccccccgccccgcbB", "OddddogdddddddddgddddggB.", "dd....bb.......ybBy...BB.", "m.....bb........bBB......"],
  "c=oxb C=oxe d=ox7 O=mef o=ox9 F=fu8 g=hi8 V=vec v=vea h=br8 j=mec J=me8 W=huf y=brb r=sac R=sa9 b=cu8 B=cua m=me5"),
 ([".....yyLLyy..............", "...yyMyMMyMyy............", "..yMmyMWWyMmyy...........", ".LyMMyWkWyWMyYy..........", "LLyyyyyWWyyyyYYcCcCcCyLL.", "yYyMMyWWWyWMyYyCcCcCcYyy.", ".YyMmyMWWyMmyY........g..", "..YYyyMMMyyyY.......hg...", "...YYyyyyyYY.h...ghg.....", ".....YYYYY....ghg........", "........................."],
  "L=brf y=brc Y=br8 M=luc m=lu8 W=luf k=lu2 c=cuc C=cue g=hic h=hi8"),
]
def iconos():
    """todos con borde oscuro de 1 px: las fichas y mejoras miden 13 x 13, las armas 27 x 13"""
    o = {}
    for n, (f, t) in list(CHICOS.items()): o[n] = contornea(np.pad(dibujo(f, t), 1), ix("melaza", 0))
    for i, (f, t) in enumerate(ARMAS): o["h_arma%d" % i] = contornea(np.pad(dibujo(f, t), 1), ix("melaza", 0))
    return o

# ---------- guardado y hoja ----------
def cuadros():
    """[(nombre, indices, ax, ay)]. El centro de un cuadro impar es el centro del pixel del medio: ancla 6 en 13 px"""
    c = [("h_panel", panel(), AN / 2, float(AL))] + [("h_farol%d" % n, farol(n), EJE, float(FH)) for n in range(5)]
    for n, a in iconos().items(): c.append((n, a, 13.5 if n.startswith("h_arma") else 6.0, 6.0))
    return c
def guarda(c, base=None):
    base = base or os.path.join(ROOT, "build/raw/tablero"); shots, arr = [], {}
    for i, (n, a, ax, ay) in enumerate(c): arr["i%d" % i] = a.astype(np.uint8); shots.append(dict(frame=n, rot=0, rots=1, w=a.shape[1], h=a.shape[0], ax=float(ax), ay=float(ay), off=0, weak=[]))
    m = dict(name="tablero", ppu=1, shots=shots); arr["meta"] = np.array(json.dumps(m)); np.savez_compressed(base + ".idx.npz", **arr); json.dump(m, open(base + ".json", "w"))
class Muestra:
    """imita Tablero.dibujar de src/js/75-hud.js a escala 1"""
    ARMAS = [None, "balas", "metralla", "remaches", "melaza", "centellas"]
    def __init__(s, w, h, c):
        s.im = np.zeros((h, w, 3), np.uint8); s.c = {n: (a, ax, ay) for n, a, ax, ay in c}; s.letra = {}
        for f in (10, 15): z = np.load(os.path.join(ROOT, "build/raw/letra%d.idx.npz" % f)); m = json.loads(str(z["meta"])); s.letra[f] = {q["frame"]: (z["i%d" % i], q) for i, q in enumerate(m["shots"])}
    def pone(s, a, x, y, alfa=1.0):
        assert x == int(x) and y == int(y), ("medio pixel", x, y); x, y = int(x), int(y); h, w = a.shape; H, W = s.im.shape[:2]; y0, x0 = max(0, -y), max(0, -x); q = a[y0:min(h, H - y), x0:min(w, W - x)]; r = s.im[y + y0:y + y0 + q.shape[0], x + x0:x + x0 + q.shape[1]]; r[q > 0] = (P.PAL[q][q > 0] * alfa + r[q > 0] * (1 - alfa)).astype(np.uint8)
    def img(s, n, x, y): a, ax, ay = s.c[n]; s.pone(a, x - ax, y - ay)
    def caja(s, x, y, w, h, i, alfa=1.0): r = s.im[int(y):int(y + h), int(x):int(x + w)]; r[:] = (P.PAL[i] * alfa + r * (1 - alfa)).astype(np.uint8)
    def ancho(s, t, f): return sum(s.letra[f]["u%d" % ord(k)][0].shape[1] - 1 for k in t)
    def texto(s, t, x, y, f=10, r=None, centro=False):
        if centro: x -= s.ancho(t, f) / 2
        x = int(np.floor(x + 0.5))
        for k in t: a, q = s.letra[f]["u%d" % ord(k)]; a = np.where((a >> 4) == 1, RAMPA[r] + np.maximum(1, a & 15), a).astype(np.uint8) if r else a; s.pone(a, x, y - int(q["ay"])); x += a.shape[1] - 1
        return x
    def num(s, n, cx, y, r=None, suf=""): t = str(n); x = cx - (s.ancho(t, 15) + s.ancho(suf, 10)) / 2; x = s.texto(t, x, y, 15, r); s.texto(suf, x, y, 10, r)
    def llama(s, X, base, vida, t, incl):
        v = min(1.0, max(0.0, vida / 100)); alto = 0 if vida <= 0 else 4 + v * 9 + np.sin(t * 13) * 0.8 + np.sin(t * 7.3) * 0.8; fy = base - 9; br = 240 if vida > 100 else 224; rd = lambda q: int(np.floor(q + 0.5))
        for i in range(int(np.ceil(alto))):
            k = i / max(1, alto); w = rd((1 - k) ** 0.7 * (3.2 + v * 1.8) * (0.7 if i == 0 else 1)); of = rd(k * k * incl * 9 + np.sin(t * 9 + i * 0.7) * k * 1.3); s.caja(X - w + of, fy - i, w * 2, 1, br + min(15, max(2, rd(13 - k * 7))))
            if w > 2 and k < 0.55: s.caja(X - w + 2 + of, fy - i, w * 2 - 4, 1, br + 15)
    def tablero(s, x, y, vida=100, peto=45, mun=(200, "CENTELLAS"), t=0.3, incl=0.0, fichas=(), mejoras=(), mate=False):
        s.img("h_panel", x + AN / 2, y + AL); s.num(vida, x + 29, y + 20, "luzmala" if vida > 100 else "sangre" if vida < 26 else None, "%"); s.texto("VIDA", x + 29, y + 32, 10, "cuero", True); n = 4 if vida <= 0 else 3 if vida < 26 else 2 if vida < 51 else 1 if vida < 76 else 0; b = y + AL - 1; s.img("h_farol%d" % n, x + 75, b); s.llama(x + 75, b, vida, t, incl)
        if mate: s.caja(x + 74, b - 7, 2, 1, 250)
        s.num(peto, x + 119, y + 20, "bronce" if peto > 100 else None if peto else "cuero", "%"); s.texto("PETO", x + 119, y + 32, 10, "cuero", True)
        if mun: s.num(mun[0], x + 183, y + 20); s.texto(mun[1], x + 183, y + 32, 10, "cuero", True)
        else: s.texto("FILO", x + 183, y + 23, 15, "cuero", True)
        for k, f in enumerate(fichas): s.img("h_ficha_" + f, x + AN + 5 + 15 * k, y + 18)
        for k, (f, i, q) in enumerate(mejoras): px = x - 19 - 14 * k; s.img("h_" + f, px, y + 18); s.caja(px - 6, y + 28, 12, 2, 2, 0.7); s.caja(px - 6, y + 28, q, 2, i)
    def tira(s, cx, y0, on, mun):
        X = int(cx - 93); Y = y0 - 32
        for i in range(6):
            x = X + 31 * i; s.caja(x + 1, Y, 29, 28, 150 if i == on else 2, 0.95 if i == on else 0.72); s.img("h_arma%d" % i, x + 15.5, Y + 9)
            if mun[i] is not None: s.texto(str(mun[i]), x + 15.5, Y + 27, 10, None if i == on else "cuero" if mun[i] else "sangre", True)
def pared(nombre, w, h, luz):
    z = np.load(os.path.join(ROOT, "build/tex", nombre + ".npz"))["idx"]; a = np.tile(z, (h // z.shape[0] + 1, w // z.shape[1] + 1))[:h, :w]; return P.PAL[P.colormap()[luz][a]]
def hoja(c, sal=None, k=4):
    W = 344; filas = [("LADRILLO", 9, 82), ("REVOQUE", 14, 52), ("CHAPA", 12, 52), ("TABLAS", 10, 52), ("AZULEJO", 13, 52)]; H = sum(f[2] for f in filas) + 54; M = Muestra(W, H, c); y = 0; x = (W - AN) // 2; ys = []
    for n, l, h in filas: M.im[y:y + h] = pared(n, W, h, l); y += h; ys.append(y - AL)
    M.im[y:] = (38, 34, 52)
    M.tablero(x, ys[0], 100, 45, (200, "CENTELLAS"), 0.3, 0.0, ("cobre", "hueso", "verdin"), (("mate", 170, 9), ("poncho", 214, 6), ("botas", 90, 11)), True); M.tira(W // 2, ys[0], 1, [None, 48, 0, 120, 7, 80])
    M.tablero(x, ys[1], 72, 0, None, 0.71, 0.5, ("cobre",)); M.tablero(x, ys[2], 38, 200, (300, "REMACHES"), 1.1, -0.6, ("hueso",), (("poncho", 214, 4),)); M.tablero(x, ys[3], 14, 100, (8, "METRALLA"), 1.52, 0.9, ("verdin",), (("botas", 90, 8),)); M.tablero(x, ys[4], 0, 3, (24, "MELAZA"), 0.2, 0.0)
    y = sum(f[2] for f in filas) + 50; px = 6
    for n in range(5): M.img("h_farol%d" % n, px + 14, y); px += 31
    for i, n in enumerate(("h_ficha_cobre", "h_ficha_hueso", "h_ficha_verdin", "h_mate", "h_poncho", "h_botas")): M.img(n, px + 8 + 16 * (i % 3), y - 36 + 18 * (i // 3))
    px += 54
    for i in range(6): M.img("h_arma%d" % i, px + 15.5 + 32 * (i % 4 if i < 4 else i - 4), y - 38 + 18 * (i // 4))
    im = Image.fromarray(M.im); sal = sal or os.path.join(ROOT, "build/hojas/tablero.png"); im.resize((W * k, H * k), 0).save(sal); return im.size, M
if __name__ == "__main__":
    c = cuadros(); guarda(c); print("tablero", len(c), "cuadros; hoja", hoja(c)[0])
