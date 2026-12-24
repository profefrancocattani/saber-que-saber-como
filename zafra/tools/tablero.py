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
LUZ = np.array([-0.28, 0.80, 0.58]); LUZ = LUZ / np.linalg.norm(LUZ); C_LUZ = np.array([1.55, 1.42, 1.18]); C_BORDE = np.array([0.34, 0.46, 0.95]); C_CIELO = np.array([0.36, 0.38, 0.52]); C_PISO = np.array([0.24, 0.15, 0.11])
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
    def luz(s, focos=(), exp=1.0, borde=0.9, suelo=-50.0, sombra=14.0):
        ss = s.ss; z = np.where(s.z < -40, suelo, s.z) if suelo > -40 else s.z; m = s.z > -40; zz = np.where(m, z, np.nan)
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
def torno(R, eje, perfil, z0=0.0, aplasta=1.0):
    """superficie de revolucion de eje vertical. perfil: lista de (y, medio ancho)"""
    ys = np.array([p[0] for p in perfil], float); ws = np.array([p[1] for p in perfil], float); w = np.interp(R.Y, ys, ws); q = w * w - (R.X - eje) ** 2; return z0 + aplasta * np.sqrt(np.maximum(q, 0)), (q > 0) & (R.Y >= ys[0]) & (R.Y <= ys[-1])

# ---------- panel ----------
CAMPOS = dict(vida=(4, 55), farol=(60, 90), peto=(95, 143), municion=(149, 200)); FILAS = (4, 32); JUNTAS = (58.0, 93.0, 146.5)
def panel():
    W, H = 204, 36; R = Relieve(W, H); X, Y = R.X, R.Y
    # contorno cortado a machete: tramos rectos con algun escalon, esquinas voladas
    def borde(v, pts): a = np.array(pts, float); return np.interp(v, a[:, 0], a[:, 1])
    arr = borde(X, [(0, 7), (1.2, 5.2), (5.6, 0.7), (6, 0.35), (21, 0.05), (21.6, 0.9), (24, 1.5), (25, 0.5), (47, 0.1), (47.5, 0.75), (62, 0.3), (88, 0.05), (89, 0.6), (112, 0.1), (113, 0.9), (131, 0.45), (132, 1.6), (133.5, 0.4), (158, 0.05), (158.6, 0.8), (178, 0.2), (196.6, 0.1), (197.2, 0.9), (202, 5.4), (204, 8.4)])
    aba = borde(X, [(0, 30.6), (3.6, 35.2), (18, 35.95), (19, 35.2), (40, 35.8), (66, 35.95), (67, 35.1), (69, 35.9), (104, 35.6), (105, 35.95), (139, 35.9), (140, 35.1), (171, 35.7), (172, 35.95), (186, 35.3), (199.4, 35.8), (202.6, 32.6), (204, 30)])
    izq = borde(Y, [(0, 0), (6, 0.5), (12, 0.05), (12.5, 0.9), (22, 0.3), (23, 0.05), (30, 0.5), (36, 0.2)]); der = borde(Y, [(0, 204), (7, 203.6), (15, 203.95), (15.5, 203.1), (17, 203.6), (27, 203.95), (28, 203.2), (36, 203.8)])
    d = np.minimum(np.minimum(Y - arr, aba - Y) * 0.94, np.minimum(X - izq, der - X)); m = d > 0
    # chapa: canto redondeado, abolladuras suaves
    z = 2.2 + 1.1 * np.sqrt(np.clip(1 - (1 - np.clip(d / 1.1, 0, 1)) ** 2, 0, 1)) + 0.22 * nubes(X, Y, 0.16, 3) + 0.05 * nubes(X, Y, 0.9, 9)
    for (a, b) in CAMPOS.values():   # campos hundidos con labio biselado
        q = np.maximum(np.maximum(a - X, X - (b + 1)), np.maximum(FILAS[0] - Y, Y - (FILAS[1] + 1))); z -= 2.4 * paso(0.95, 0.0, q)
    n = nubes(X, Y, 0.22, 21); col = mezcla(lin("#34363f"), lin("#5b5f6a"), paso(-0.5, 0.7, n + 0.35 * nubes(X, Y, 0.9, 5))); R.pon(z, m, col, spec=0.55, gloss=20, metal=0.55)
    ox = paso(0.16, 0.42, nubes(X, Y, 0.17, 44) + 0.25 * nubes(X, Y, 0.8, 45)); R.tine(m & (ox > 0), mezcla(lin("#3c1a12"), lin("#7a3416"), paso(-0.4, 0.5, nubes(X, Y, 0.7, 46))), ox * 0.75, metal=0.0, spec=0.05)
    # flejes de las juntas: una tira apenas mas alta, con canto propio
    for c, an in zip(JUNTAS, (1.55, 1.55, 1.95)):
        q = np.abs(X - c); f = (q < an) & (Y > 3) & m; R.pon(3.15 + 0.35 * np.sqrt(np.clip(1 - (q / an) ** 4, 0, 1)) + 0.06 * nubes(X, Y, 0.5, 61), f, mezcla(lin("#3f424d"), lin("#666b77"), paso(-0.5, 0.6, nubes(X, Y, 0.35, 62))), spec=0.6, gloss=24, metal=0.6)
    # filete de bronce: media cana gastada que sigue el borde de arriba
    yc = arr + 1.55 + 0.18 * nubes(X, X * 0, 0.12, 71); rr = 1.42 + 0.16 * nubes(X, X * 0, 0.3, 72); b = Y - yc; f = (np.abs(b) < rr) & m & (X > 3.0) & (X < 201.0); zf = 3.0 + 1.05 * np.sqrt(np.clip(rr * rr - b * b, 0, None)) + 0.08 * nubes(X, Y, 0.6, 73); g = R.pon(zf, f, mezcla(lin("#8a6416"), lin("#c79a2c"), paso(-0.6, 0.5, nubes(X, Y * 0.4, 0.3, 74))), spec=1.0, gloss=34, metal=1.0)
    gas = paso(0.24, 0.40, nubes(X, Y * 0.25, 0.11, 81) + 0.2 * nubes(X, Y, 0.9, 82)); R.tine(f & (gas > 0), lin("#53535a"), gas * 0.9, metal=0.6, spec=0.5)
    ver = paso(0.20, 0.42, nubes(X, Y * 0.5, 0.14, 97) + 0.3 * nubes(X, Y, 0.8, 92) + 0.10 * (b > 0.2)); R.tine(f & (ver > 0), mezcla(lin("#1f6a5e"), lin("#5fb79b"), paso(-0.3, 0.6, nubes(X, Y, 0.7, 93))), ver * 0.92, metal=0.0, spec=0.08)
    # remaches
    for x, y, r in [(c, y, 1.45) for c in JUNTAS for y in (8.0, 20.4)] + [(c, 33.9, 1.3) for c in JUNTAS] + [(2.35, 11.0, 1.3), (2.35, 26.4, 1.3), (202.35, 11.6, 1.25), (202.35, 25.8, 1.25)] + [(x, 34.35, 0.95) for x in (12, 24, 36, 48, 69, 81, 104, 115, 126, 137, 158, 169, 180, 191)]:
        z1, m1 = cupula(R, x, y, r, r * 0.95, 3.1); R.pon(z1, m1, lin("#767b86"), spec=0.9, gloss=30, metal=0.7)
        a = np.hypot(X - x - 0.2, Y - y - 0.5); R.tine((a > r) & (a < r + 0.55) & m & (Y > y), lin("#0c0a10"), 0.6)
    # chorreaduras de verdin y hollin
    for x, y, l, k in [(56.9, 9.6, 8, .8), (92.4, 21.9, 7, .7), (147.4, 9.4, 10, .75), (2.6, 12.4, 8, .6), (202.2, 27.0, 6, .7), (38.5, 3.2, 1.4, .8), (124, 3.2, 1.2, .8)]:
        q = (np.abs(X - x - 0.25 * ruido(Y, Y * 0, 0.5, 5)) < 0.62) & (Y > y) & (Y < y + l) & m; R.tine(q, lin("#3f9681"), k * paso(y + l, y + l * 0.3, Y), metal=0.0, spec=0.08)
    ho = np.clip(np.exp(-((X - 75.5) / 15.0) ** 2) * paso(15, 0, Y) * (0.75 + 0.5 * nubes(X, Y, 0.35, 33)), 0, 0.85); R.tine(m, lin("#07060a"), ho, spec=0.05)
    R.luz(exp=0.92, borde=0.75, suelo=-50, sombra=7.0); rgb, al, _ = R.baja()
    idx = a_paleta(rgb, al, normal=np.concatenate([rampas("hierro"), rampas("bronce"), rampas("verdin", desde=2, hasta=13), rampas("oxido", hasta=9), rampas("cuero", hasta=8), rampas("melaza", hasta=8)]), dither=0.012, sharpen=0.45, contrast=1.12, sat=1.1)
    # fondo de los campos: liso, tonos 1 a 3, mas oscuro contra el labio de arriba y la izquierda
    yy, xx = np.mgrid[0:H, 0:W]; f0, f1 = FILAS
    for k, (a, b) in CAMPOS.items():
        t = 1.25 + 1.1 * ((yy - f0) / (f1 - f0)) + 0.55 * nubes(xx, yy * 1.6, 0.05, 130 + a); t = np.where((yy <= f0 + 1) | (xx <= a), 1, np.clip(np.round(t), 1, 3)).astype(int); g = (xx >= a) & (xx <= b) & (yy >= f0) & (yy <= f1); r = "noche" if k == "farol" else "hierro"; idx[g] = (RAMPA[r] + np.minimum(t, 2 if k == "farol" else 3))[g]
    return idx
