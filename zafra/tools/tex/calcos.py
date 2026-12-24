"""calcos.py: calcos de pared de ZAFRA dibujados en 2D: carteles esmaltados, manchas, marcas, papeles y tizas.

  python3 tools/tex/calcos.py [--solo d_mancha0,d_quemado]
      Completo: build/raw/calcos.idx.npz y build/hojas/calcos.png. Con --solo es un vistazo aparte en build/vista/calcos.idx.npz, que no se empaqueta.
Todo se dibuja en pixeles (2 por unidad del juego), con supermuestreo S, altura propia y la misma luz que el escultor.
La letra de los carteles es propia: trazos parejos y esquinas redondas, calzados al pixel.
"""
import os, sys
import numpy as np
AQUI = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(AQUI, ".."))
import arte, palette as P
S = 4

# ---------- base ----------
def hx(h): return P.srgb2lin(np.array([(h >> 16) & 255, (h >> 8) & 255, h & 255], float))
def sat(x): return np.clip(x, 0, 1)
def ss(a, b, x): t = sat((x - a) / (b - a)); return t * t * (3 - 2 * t)
def mezcla(a, b, t): return a + (b - a) * np.asarray(t)[..., None]
def grilla(w, h): y, x = np.mgrid[0:h * S, 0:w * S]; return (x + .5) / S, (y + .5) / S
def _h(ix, iy, s):
    h = (ix.astype(np.int64) * 374761393 + iy.astype(np.int64) * 668265263 + int(s) * 2147483 + 1274126177) & 0xffffffff
    h = ((h ^ (h >> 13)) * 1274126177) & 0xffffffff; h ^= h >> 16; h = (h * 2246822519) & 0xffffffff; return ((h ^ (h >> 13)) & 0xffff) / 65535.0
def ruido(X, Y, fr, s=0):
    x, y = X * fr, Y * fr; ix, iy = np.floor(x), np.floor(y); u, v = x - ix, y - iy; u = u * u * (3 - 2 * u); v = v * v * (3 - 2 * v)
    a, b, c, d = _h(ix, iy, s), _h(ix + 1, iy, s), _h(ix, iy + 1, s), _h(ix + 1, iy + 1, s); return ((a + (b - a) * u) * (1 - v) + (c + (d - c) * u) * v) * 2 - 1
def fbm(X, Y, fr, s=0, n=4):
    r = 0; a = 1; t = 0
    for i in range(n): r = r + a * ruido(X + i * 17.3, Y - i * 9.1, fr, s + i * 31); t += a; a *= .5; fr *= 2
    return r / t
def cresta(X, Y, fr, s=0, n=3):
    r = 0; a = 1; t = 0
    for i in range(n): r = r + a * (1 - 2 * np.abs(ruido(X + i * 5.3, Y + i * 3.7, fr, s + i * 13))); t += a; a *= .5; fr *= 2
    return r / t
def difu(a, r):
    k = max(1, int(round(r * S)))
    for _ in range(2):
        for ax in (0, 1):
            p = np.pad(a, [(k, k + 1) if i == ax else (0, 0) for i in (0, 1)], mode="edge"); c = np.cumsum(p, axis=ax); n = a.shape[ax]
            hi, lo = (c[2 * k:2 * k + n], c[:n]) if ax == 0 else (c[:, 2 * k:2 * k + n], c[:, :n]); a = (hi - lo) / (2 * k)
    return a

# ---------- distancias (negativo = adentro), en pixeles ----------
def caja(X, Y, x0, y0, x1, y1, r=0):
    dx, dy = np.abs(X - (x0 + x1) / 2) - (x1 - x0) / 2 + r, np.abs(Y - (y0 + y1) / 2) - (y1 - y0) / 2 + r
    return np.hypot(np.maximum(dx, 0), np.maximum(dy, 0)) + np.minimum(np.maximum(dx, dy), 0) - r
def tramo(X, Y, ax, ay, bx, by, w0, w1=None):
    w1 = w0 if w1 is None else w1; ex, ey = bx - ax, by - ay; t = sat(((X - ax) * ex + (Y - ay) * ey) / max(1e-9, ex * ex + ey * ey)); return np.hypot(X - ax - ex * t, Y - ay - ey * t) - (w0 + (w1 - w0) * t)
def poli(X, Y, p):
    d = np.full(X.shape, 1e9); s = np.ones(X.shape); n = len(p)
    for i in range(n):
        (x1, y1), (x0, y0) = p[i], p[i - 1]; ex, ey = x0 - x1, y0 - y1; wx, wy = X - x1, Y - y1; t = sat((wx * ex + wy * ey) / max(1e-9, ex * ex + ey * ey)); d = np.minimum(d, (wx - ex * t) ** 2 + (wy - ey * t) ** 2)
        c1, c2, c3 = Y >= y1, Y < y0, ex * wy > ey * wx; s = np.where((c1 & c2 & c3) | (~c1 & ~c2 & ~c3), -s, s)
    return s * np.sqrt(d)
def smin(a, b, k): h = np.maximum(k - np.abs(a - b), 0) / k; return np.minimum(a, b) - h * h * k * .25
def curva(p, n=9):
    """suaviza una lista de puntos (Catmull-Rom)"""
    q = [np.array(a, float) for a in p]; q = [2 * q[0] - q[1]] + q + [2 * q[-1] - q[-2]]; o = []
    for i in range(1, len(q) - 2):
        for t in np.linspace(0, 1, n, endpoint=False): a, b, c, d = q[i - 1:i + 3]; o.append(.5 * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (3 * b - a - 3 * c + d) * t ** 3))
    return o + [q[-2]]
def sello(u, v):
    """luna del ingenio cruzada por una cania; radio 1, v hacia arriba"""
    d = np.maximum(np.hypot(u, v) - 1, .70 - np.hypot(u - .40, v - .06)); d = np.minimum(d, np.maximum(np.abs(u - .36) - .13, np.abs(v + .05) - .92))
    for g in (-1, 1): d = np.minimum(d, tramo(u, v, .36, .42, .36 + g * .36, .86, .10, .09)); d = np.minimum(d, tramo(u, v, .36 + g * .36, .86, .36 + g * .62, .56, .09, .03))
    return d

# ---------- luz: la misma llave y los mismos ambientes que sculpt.hpp ----------
LL = np.array([-.40, .72, .58]); LL = LL / np.linalg.norm(LL); HV = LL + np.array([0, 0, 1.]); HV = HV / np.linalg.norm(HV)
def alumbrar(col, z, spec=.15, gloss=12, sombra=None):
    gy, gx = np.gradient(z, 1.0 / S); n = np.dstack([-gx, gy, np.ones_like(z)]); n = n / np.linalg.norm(n, axis=2, keepdims=True); nl = sat(n @ LL); sp = sat(n @ HV) ** gloss * spec * (np.asarray(gloss) + 6) * .045
    k = np.ones_like(z) if sombra is None else sombra; amb = np.array([.24, .15, .11]) + (np.array([.36, .38, .52]) - np.array([.24, .15, .11])) * (n[..., 1:2] * .5 + .5); key = np.array([1.55, 1.42, 1.18]); c = col * (key * (nl * k)[..., None] + amb) + key * (sp * k)[..., None]; return c / (1 + c * .18)
def cerrar(nombre, col, a, ax=None, ay=None, corte=.5):
    """baja el supermuestreo y arma el cuadro"""
    h, w = a.shape[0] // S, a.shape[1] // S; f = lambda m: m.reshape(h, S, w, S, -1).mean((1, 3)); A = f(a)[..., 0]; C = f(col * a[..., None]) / np.maximum(A, 1e-6)[..., None]
    al = (A >= corte).astype(float); p = np.pad(al, 1); al[(p[:-2, 1:-1] + p[2:, 1:-1] + p[1:-1, :-2] + p[1:-1, 2:] == 0)] = 0
    return dict(frame=nombre, rgb=np.round(np.clip(P.lin2srgb(np.clip(C, 0, 1)), 0, 255)).astype(np.uint8), alpha=al, emit=None, ax=w / 2 if ax is None else ax, ay=h / 2 if ay is None else ay)

# ---------- letra propia de carteles ----------
def _aro(X, Y, x0, y0, x1, y1, v, h, R): return np.maximum(caja(X, Y, x0, y0, x1, y1, R), -caja(X, Y, x0 + v, y0 + h, x1 - v, y1 - h, max(.4, R - v * .9)))
def _panza(X, Y, x0, y0, x1, y1, v, h, R):
    m = (x0 + x1) / 2; return np.maximum(np.minimum(caja(X, Y, x0, y0, x1, y1, R), caja(X, Y, x0, y0, m, y1)), -np.minimum(caja(X, Y, x0 + v, y0 + h, x1 - v, y1 - h, max(.4, R - v * .9)), caja(X, Y, x0 + v, y0 + h, m, y1 - h)))
def ancho(c, W, v): return v if c == "I" else (W + max(2, round(v * .7)) if c == "M" else W)
def letra(c, X, Y, W, H, v, h):
    b = lambda *q: caja(X, Y, *q); u = lambda *q: np.minimum.reduce(q); no = lambda a, q: np.maximum(a, -q); R = min(W * .46, H * .26); m = round(H * .5 - h / 2); base = {"Ó": "O", "Á": "A", "Ñ": "N"}.get(c, c)
    if base == "A": d = no(_aro(X, Y, 0, 0, W, H + R + 9, v, h, R), b(-9, H, W + 9, H + 99)); d = u(d, b(0, round(H * .56), W, round(H * .56) + h))
    elif base == "B": d = u(_panza(X, Y, 0, 0, W - (1 if W > 6 else 0), m + h, v, h, min(R, H * .22)), _panza(X, Y, 0, m, W, H, v, h, min(R, H * .22)))
    elif base == "C": d = no(_aro(X, Y, 0, 0, W, H, v, h, R), b(W * .55, H * .36, W + 9, H * .64))
    elif base == "D": d = _panza(X, Y, 0, 0, W, H, v, h, R)
    elif base == "E": d = u(b(0, 0, v, H), b(0, 0, W, h), b(0, m, W - max(1, round(W * .14)), m + h), b(0, H - h, W, H))
    elif base == "G": y = round(H * .50); d = u(no(_aro(X, Y, 0, 0, W, H, v, h, R), b(W * .55, H * .33, W + 9, y)), b(round(W * .52), y, W, y + h))
    elif base == "H": d = u(b(0, 0, v, H), b(W - v, 0, W, H), b(0, m, W, m + h))
    elif base == "I": d = b(0, 0, v, H)
    elif base == "J": d = u(no(_aro(X, Y, 0, H * .3, W, H, v, h, R), b(-9, -9, W + 9, H * .68)), b(W - v, 0, W, H * .72))
    elif base == "L": d = u(b(0, 0, v, H), b(0, H - h, W, H))
    elif base == "M": q = H * .66; d = u(b(0, 0, v, H), b(W - v, 0, W, H), poli(X, Y, [(0, 0), (v * 1.1, 0), (W / 2 + v * .45, q), (W / 2 - v * .45, q)]), poli(X, Y, [(W, 0), (W - v * 1.1, 0), (W / 2 - v * .45, q), (W / 2 + v * .45, q)]))
    elif base == "N": d = u(b(0, 0, v, H), b(W - v, 0, W, H), poli(X, Y, [(0, 0), (v * 1.15, 0), (W, H), (W - v * 1.15, H)]))
    elif base == "O": d = _aro(X, Y, 0, 0, W, H, v, h, R)
    elif base == "P": d = u(b(0, 0, v, H), _panza(X, Y, 0, 0, W, round(H * .56), v, h, min(R, H * .24)))
    elif base == "R": y = round(H * .54); d = u(b(0, 0, v, H), _panza(X, Y, 0, 0, W, y, v, h, min(R, H * .23)), poli(X, Y, [(W * .36, y - h), (W * .36 + v * 1.1, y - h), (W, H), (W - v * 1.15, H)]))
    elif base == "S": r = min(R, H * .22); d = u(no(_aro(X, Y, 0, 0, W, m + h, v, h, r), b(W * .5, H * .27, W + 9, m)), no(_aro(X, Y, 0, m, W, H, v, h, r), b(-9, m + h, W * .5, H * .73)))
    elif base == "T": x = round((W - v) / 2); d = u(b(0, 0, W, h), b(x, 0, x + v, H))
    elif base == "U": d = u(no(_aro(X, Y, 0, -9, W, H, v, h, R), b(-9, -99, W + 9, H * .5)), b(0, 0, v, H * .6), b(W - v, 0, W, H * .6))
    elif base == "V": d = u(poli(X, Y, [(0, 0), (v * 1.1, 0), (W / 2 + v * .5, H), (W / 2 - v * .5, H)]), poli(X, Y, [(W, 0), (W - v * 1.1, 0), (W / 2 - v * .5, H), (W / 2 + v * .5, H)]))
    elif base == "Z": d = u(b(0, 0, W, h), b(0, H - h, W, H), poli(X, Y, [(W - v * 1.3, h * .5), (W, h * .5), (v * 1.3, H - h * .5), (0, H - h * .5)]))
    else: d = np.full(X.shape, 1e9)
    if c in "ÓÁ": d = np.minimum(d, poli(X, Y, [(W * .5, -4.6), (W * .5 + max(2.2, v * .95), -4.6), (W * .5 + .4, -1.2), (W * .5 - max(1.3, v * .5), -1.2)]))
    if c == "Ñ": d = np.minimum(d, np.minimum(np.minimum(b(1, -3, W * .5, -1.6), b(W * .4, -3.4, W - 2, -2.0)), b(W - 2.6, -4.4, W - 1, -2.6)))
    return d
def palabra(X, Y, t, cx, y0, H, v, h, gap, maximo=110):
    """palabra centrada en cx; elige el ancho entero mas grande que entra"""
    W = 16
    while W > 4 and sum(ancho(c, W, v) for c in t) + gap * (len(t) - 1) > maximo: W -= 1
    tot = sum(ancho(c, W, v) for c in t) + gap * (len(t) - 1); x = int(round(cx - tot / 2)); d = np.full(X.shape, 1e9)
    for c in t: a = ancho(c, W, v); d = np.minimum(d, letra(c, X - x, Y - y0, a, H, v, h)); x += a + gap
    return d
# letra chica de 3x5
MINI = dict(A="010101111101101", B="110101110101110", C="011100100100011", D="110101101101110", E="111100110100111", F="111100110100100", G="011100101101011", H="101101111101101", I="111010010010111", J="001001001101010", K="101101110101101", L="100100100100111", M="1000111011101011000110001", N="10011101101110011001", O="111101101101111", P="110101110100100", R="110101110101101", S="011100010001110", T="111010010010010", U="101101101101111", V="101101101101010", X="101101010101101", Y="101101010010010", Z="111001010100111")
MINI.update({"0": "111101101101111", "1": "010110010010111", "2": "110001010100111", "3": "110001010001110", "4": "101101111001001", "5": "111100110001110", "6": "011100111101111", "7": "111001010010010", "8": "111101111101111", "9": "111101111001110", ".": "000000000000010", " ": "0" * 15})
def largo(t): return sum(len(MINI[c]) // 5 + 1 for c in t) - 1
def mini(w, h, t, x, y):
    m = np.zeros((h, w))
    for c in t:
        n = len(MINI[c]) // 5; g = np.array([int(k) for k in MINI[c]]).reshape(5, n); hh, ww = min(5, h - y), min(n, w - x)
        if ww > 0 and hh > 0: m[y:y + hh, x:x + ww] = np.maximum(m[y:y + hh, x:x + ww], g[:hh, :ww])
        x += n + 1
    return np.kron(m, np.ones((S, S)))

# ---------- chapa esmaltada ----------
def tornillo(X, Y, x, y, r=2.3, ang=.6):
    d = np.hypot(X - x, Y - y); u = (X - x) * np.cos(ang) + (Y - y) * np.sin(ang); return d - r, np.where(d < r, 1.5 * np.sqrt(sat(1 - (d / (r + .2)) ** 2)) - .9 * (np.abs(u) < .42), 0)
def chapa(X, Y, d, campo, signo, color, sem, filete=None, tor=(), gasto=1.0, rasgu=(), bajo=None):
    """d = contorno; signo = lista de (distancia, color) que se pinta sobre el campo"""
    w, h = X.shape[1] / S, X.shape[0] / S; n = fbm(X, Y, .07, sem) * .5 + .5; col = np.ones(X.shape + (3,)) * hx(campo); col = col * (.80 + .36 * n)[..., None]
    if filete is not None: col = mezcla(col, hx(color), filete < 0)
    for q, c in signo: col = mezcla(col, hx(color if c is None else c) * 1.0, ss(.12, -.12, q))
    z = 1.7 * ss(0, 2.4, -d) + 1.2 * (1 - ((Y - h / 2) / (h / 2)) ** 2)
    # reflejo diagonal del esmalte y mugre que baja
    col = col * (1 + .16 * ss(9, 0, np.abs(X + .55 * Y - w * .30 - 6)) + .10 * ss(4, 0, np.abs(X + .55 * Y - w * .30 - 22)))[..., None]; col = col * (1 - .30 * ss(.52, .75, fbm(X, Y * .22, .16, sem + 5) * .5 + .5) - .22 * ss(h * .6, h, Y))[..., None]
    # saltaduras: borde, tornillos y algun golpe suelto; abajo asoma la chapa oxidada con un filo de base clara
    c = .55 * fbm(X, Y, .13, sem + 9, 4) + .30 * fbm(X, Y, .45, sem + 3, 2) + .62 * np.exp(np.minimum(d, 0) / 1.7) * (.55 + .6 * n)
    for i, (tx, ty) in enumerate(tor): c = c + .60 * np.exp(-np.maximum(np.hypot(X - tx, Y - ty) - 2.6, 0) / 1.7)
    for (gx, gy, gr) in (bajo or ()): c = c + .75 * ss(gr, 0, np.hypot(X - gx, Y - gy))
    u = .52 / max(.4, gasto); hueco = c - u; ox = fbm(X, Y, .5, sem + 21, 3) * .5 + .5; hierro = mezcla(np.ones(col.shape) * hx(0x1c1216), hx(0x9a3f14), ss(.35, .75, ox)); col = mezcla(col, hx(0xcdbb98), ss(-.075, -.03, hueco) * .75); col = mezcla(col, hierro, ss(-.02, .02, hueco)); z = z - .85 * ss(-.04, .04, hueco)
    for r in rasgu: k = ss(.35, -.35, r); col = mezcla(col, mezcla(np.ones(col.shape) * hx(0x2a1c1e), hx(0x8a8a90), ss(.2, .9, ox)), k); z = z - 1.1 * ss(.5, -.5, r); col = mezcla(col, hx(0xcdbb98), ss(.9, .55, r) * (1 - k) * .5)
    # chorreadas de oxido
    st = np.zeros(X.shape); f = (hueco > 0) * 1.0; ac = np.zeros(X.shape[1]); ve = ruido(X, Y * 0, .8, sem + 40)[0] * .5 + .5; dec = .5 ** (1 / (S * (.8 + 6 * ve ** 2)))
    for j in range(X.shape[0]): ac = np.maximum(ac * dec, f[j]); st[j] = ac
    col = mezcla(col, hx(0x2c150e), sat(st * (.25 + .6 * (ox > .45)) * (1 - f)) * .48)
    so = np.ones(X.shape)
    for i, (tx, ty) in enumerate(tor):
        q, zt = tornillo(X, Y, tx, ty, ang=.5 + i * 1.3); so = so * (1 - .55 * ss(1.2, -.6, np.hypot(X - tx - .8, Y - ty - 1.0) - 2.4) * (q > 0)); col = np.where((q < 0)[..., None], mezcla(np.ones(col.shape) * hx(0x8c8e98), hx(0x8a3a14), ss(.45, .7, ox)), col); z = np.where(q < 0, z + 0 * z + zt + .4, z)
    c = alumbrar(col, difu(z, .3), .42 * (1 - ss(-.02, .02, hueco)) + .04, 26, so); c = c * (1 - .55 * ss(-1.0, 0, d) * ((Y > h * .5) | (X > w * .5)))[..., None]; return c
def cartel(nombre, t, campo, color, sem, H=18, y0=15, v=3, h=3, gap=3, chico=True, gasto=1.0, doble=False, rasgu=False, bajo=None, maximo=104, tor=((7.5, 20), (120.5, 20))):
    w, hh = 128, 40; X, Y = grilla(w, hh); ab = .35 * ruido(X, Y, .09, sem + 2); d = caja(X, Y, .4, .4, w - .4, hh - .4, 3.2) + ab * .6; f = caja(X, Y, 3, 3, w - 3, hh - 3, 3); fil = np.maximum(f, -f - 1)
    if doble: g = caja(X, Y, 5, 5, w - 5, hh - 5, 2); fil = np.minimum(fil, np.maximum(g, -g - 1))
    sg = [(palabra(X, Y, t, w / 2, y0, H, v, h, gap, maximo), None)]
    if chico: tx = "INGENIO EL DESVELO"; sg.append((.5 - mini(w, hh, tx, 64 - largo(tx) // 2, 6), None))
    ra = [np.maximum(tramo(X, Y, 99 + i * 5.5, 2 + i * 1.5, 88 + i * 5.5, 35 + i * 1.0, .15, .75), -9e9) + .25 * ruido(X, Y, .6, sem + i) for i in range(4)] if rasgu else ()
    c = chapa(X, Y, d, campo, sg, color, sem, fil, tor, gasto, ra, bajo); return cerrar(nombre, c, (d < 0) * 1.0)
def flecha(nombre, der):
    w, h = 80, 40; X, Y = grilla(w, h); Q = X if der else w - X; ab = .3 * ruido(X, Y, .1, 71 + der); pt = lambda k: [(k, k), (w - 21 - k * .4, k), (w - 1 - k * 1.45, h / 2), (w - 21 - k * .4, h - k), (k, h - k)]
    d = poli(Q, Y, pt(.5)) + ab * .5; f = poli(Q, Y, pt(3)); fil = np.maximum(f, -f - 1); a = np.minimum(caja(Q, Y, 15, 15, 42, 25), poli(Q, Y, [(39, 7), (65, 20), (39, 33)]))
    c = chapa(X, Y, d, 0x1c3a86, [(a, None)], 0xf6ecd0, 71 + der * 7, fil, ((9 if der else w - 9, 20),), 1.0); return cerrar(nombre, c, (d < 0) * 1.0)

# ---------- melaza ----------
def liquido(X, Y, d, sem):
    """d = contorno liso. Borde pardo fino, centro casi negro, brillo mojado"""
    n = fbm(X, Y, .09, sem) * .5 + .5; gr = 1 - np.exp(np.minimum(d, 0) / 2.4); col = mezcla(np.ones(X.shape + (3,)) * hx(0x74360e), hx(0x230b08), ss(.12, .72, gr)); col = col * (.75 + .5 * n)[..., None]
    z = 3.0 * gr + 1.1 * gr * fbm(X, Y, .13, sem + 4, 3); return alumbrar(col, difu(z, .4), 1.05, 60)
def espejo(X, Y, d, sem):
    """charco visto de arriba: liso, con menisco, media luna de brillo y reflejo de la noche"""
    w = X.max(); n = fbm(X, Y, .05, sem) * .5 + .5; dd = difu(d, 1.2); gy, gx = np.gradient(dd, 1.0 / S); lado = -(gx * -.62 + -gy * .78)  # 1 = orilla que mira a la luz
    col = mezcla(np.ones(X.shape + (3,)) * hx(0x74360e), hx(0x1c0a0a), ss(0, -3.2, d)); col = mezcla(col, hx(0x2c2a5a), ss(.45, .85, n + .25 * (1 - (X + Y) / (2 * w))) * ss(-3, -9, d) * .75)
    onda = np.sin((np.hypot(X - w * .52, (Y - w * .46) * 1.25) + 2.0 * ruido(X, Y, .06, sem + 2)) * .62); col = mezcla(col, hx(0x5f6aa8), ss(.90, 1.0, onda) * ss(-6, -10, d) * ss(.35, .7, n) * .55)
    b1 = ss(1.5, .4, np.abs(d + 4.6 + 1.2 * ruido(X, Y, .10, sem + 5))) * ss(-.35, -.75, lado); b2 = ss(1.2, .3, np.abs(d + 3.6)) * ss(.45, .85, lado); col = mezcla(col, hx(0xfff0cc), sat(b1 * 1.2)); col = mezcla(col, hx(0xb86a1c), b2 * .85)
    z = 1.7 * (1 - np.exp(np.minimum(d, 0) / 1.3)); return alumbrar(col, difu(z, .35), .5, 40)
def mancha(nombre, k):
    w, h = 56, 80; X, Y = grilla(w, h); R = np.random.RandomState(40 + k); wob = 1.1 * fbm(X, Y, .16, 60 + k, 3); d = np.full(X.shape, 1e9)
    def add(e, s=3.0): nonlocal d; d = smin(d, e, s)
    def gota(x, y, l, r): add(tramo(X, Y, x, y, x + R.uniform(-.8, .8), y + l, r, r * .62), 3.2); add(np.hypot(X - x, (Y - y - l) * .8) - r * 1.28, 1.6)
    if k == 0:   # estallido con chorreadas largas
        for a in range(9): t = a * .72; r = R.uniform(4, 8); add(np.hypot(X - 27 - np.cos(t) * R.uniform(4, 11), Y - 17 - np.sin(t) * R.uniform(3, 7)) - r)
        for x, l, r in ((13, 30, 1.5), (20, 50, 2.1), (27, 24, 1.4), (33, 38, 1.8), (41, 18, 1.3)): gota(x, 20, l, r)
        sal = 16
    elif k == 1: # rociada en diagonal
        for i in range(8): t = i / 7; add(np.hypot((X - 7 - 40 * t) * .8, Y - 40 + 30 * t + 9 * np.sin(t * 3)) - (2.2 + 5.4 * np.sin(t * 2.7 + .25)))
        for x, l, r in ((18, 20, 1.3), (26, 40, 1.9), (34, 28, 1.6), (42, 46, 1.8)): gota(x, 30 - (x - 18) * .5, l, r)
        sal = 20
    else:        # mano arrastrada hacia abajo
        add(np.hypot((X - 29) * 1.0, (Y - 35) * .92) - 10.6)
        for (ax, ay, bx, by, r) in ((22, 28, 16.5, 11.5, 3.2), (27, 26, 26, 6, 3.3), (33.5, 26, 35.5, 8, 3.2), (37.5, 30, 45, 17, 2.8), (20, 39, 7, 30, 3.4)): add(tramo(X, Y, ax, ay, bx, by, r * .92, r), 1.8)
        for i, (x, l) in enumerate(((21.5, 29), (27, 41), (32.5, 35), (37, 22))): e = tramo(X, Y, x, 37, x + 1.2, 37 + l, 2.7, .9) + 1.7 * ss(.1, .75, fbm(X * 1.6, Y * .22, .3, 90 + i) * .5 + .5) * ss(44, 60, Y); add(e, 1.4)
        sal = 5
    for i in range(sal): a = R.uniform(0, 6.3); q = R.uniform(15, 27); r = R.uniform(.7, 1.9); x, y = 28 + np.cos(a) * q, 20 + np.sin(a) * q * .85; d = np.minimum(d, np.hypot((X - x), (Y - y) * .8) - r) if 2 < x < w - 2 and 2 < y < h - 3 else d
    d = d + wob * (.9 if k != 2 else .45); m = np.maximum(d, caja(X, Y, .5, .5, w - .5, h - .5)); return cerrar(nombre, liquido(X, Y, m, 20 + k * 7), (m < 0) * 1.0)
def charco(nombre, k):
    w = h = 76; X, Y = grilla(w, h); K = 1.16; X, Y = (X - 38) / K + 36, (Y - 38) / K + 36; R = np.random.RandomState(7 + k); d = np.full(X.shape, 1e9); B = [((34, 34), 19), ((47, 41), 14), ((22, 42), 12), ((40, 24), 11), ((52, 28), 6)] if k == 0 else [((26, 27), 15), ((38, 37), 15), ((49, 48), 12), ((22, 38), 8), ((56, 57), 5), ((41, 24), 7)]
    for (x, y), r in B: d = smin(d, np.hypot(X - x, (Y - y) * 1.12) - r, 7)
    d = d + 2.6 * fbm(X, Y, .10, 80 + k * 5, 3)
    for i in range(9): a = R.uniform(0, 6.3); q = R.uniform(26, 34); x, y = 36 + np.cos(a) * q, 36 + np.sin(a) * q * .95; d = np.minimum(d, np.hypot(X - x, Y - y) - R.uniform(.9, 2.3))
    d = np.maximum(d, caja(X, Y, 36 - 37.5 / K, 36 - 37.5 / K, 36 + 37.5 / K, 36 + 37.5 / K)); return cerrar(nombre, espejo(X, Y, d, 50 + k * 9), (d < 0) * 1.0)

# ---------- marcas ----------
def agujero(nombre, k):
    """balazo: agujero negro redondo, cascara saltada con luz abajo a la derecha y tres rajas"""
    w = h = 14; X, Y = grilla(w, h); x, y = X - 7, Y - 7; a = np.arctan2(y, x); r = np.hypot(x, y); R1 = 4.55 + .55 * np.sin(a * 3 + k * 2.2 + .5) + .30 * np.sin(a * 5 + k); d = r - R1; ra = np.full(X.shape, 1e9)
    for g in ((.35, 2.5, 4.5) if k == 0 else (1.2, 3.3, 5.4)): ra = np.minimum(ra, tramo(x, y, np.cos(g) * 2, np.sin(g) * 2, np.cos(g + .15) * 6.4, np.sin(g + .15) * 6.4, .70, .45))
    luz = ss(-.55, .75, (x * .62 + y * .78) / np.maximum(r, .3)); col = mezcla(np.ones(X.shape + (3,)) * hx(0x5a463e), hx(0xe8d8b4), luz); col = mezcla(col, hx(0x1c1216), (ra < 0) * (r > 2.6)); col = mezcla(col, hx(0x030206), ss(.35, -.35, np.hypot(x + .2, y + .2) - 2.35)); return cerrar(nombre, col, (np.minimum(d, ra) < 0) * 1.0)
def quemado(nombre):
    """marca de explosion: centro carbonizado, chorros de hollin de largo desparejo y borde tramado"""
    w = h = 96; X, Y = grilla(w, h); x, y = X - 48, Y - 48; r = np.hypot(x, y) / 1.30; a = np.arctan2(y, x) + .10 * fbm(X, Y, .07, 31); R = np.random.RandomState(9); largo = 21 + 3.5 * ruido(np.cos(a) * 2, np.sin(a) * 2, 1.0, 5)
    for i in range(17): c = i * 2 * np.pi / 17 + R.uniform(-.17, .17); an = R.uniform(.05, .13); q = np.abs((a - c + np.pi) % (2 * np.pi) - np.pi); largo = np.maximum(largo, (23 + 16 * R.uniform(.15, 1) ** 1.3) * np.exp(-(q / an) ** 2 * .5) + 20 * (1 - np.exp(-(q / an) ** 2 * .5)))
    e = r / np.minimum(largo, 36); f = 1 - ss(.45, 1.05, e); n = fbm(X, Y, .22, 11) * .5 + .5; vet = cresta(np.cos(a) * 10, np.sin(a) * 10, 1.0, 21, 2) * .5 + .5
    col = mezcla(np.ones(X.shape + (3,)) * hx(0x3a2420), hx(0x07050a), ss(.10, .70, f + .20 * (vet - .5))); col = mezcla(col, hx(0x4c4450), ss(.60, .85, n) * ss(.62, .25, e) * .55); br = (ruido(X, Y, .5, 13) > .66) & (e < .6); col = np.where(br[..., None], hx(0x74604e), col)
    b = np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]) / 16.0 + .04; ped = np.kron(np.tile(b, (h // 4, w // 4)), np.ones((S, S))); fm = f.reshape(h, S, w, S).mean((1, 3)); fm = np.kron(fm, np.ones((S, S))); al = fm * 1.9 > ped
    return cerrar(nombre, alumbrar(col, difu(.7 * n, .3), .05, 8), al * 1.0)
def zarpazo(nombre, k):
    """cuatro surcos hondos: fondo negro, filo iluminado abajo a la derecha y cascaras saltadas"""
    w = h = 60; X, Y = grilla(w, h); d = np.full(X.shape, 1e9); G = [((11, 9), (17, 30), (11, 54), 2.6), ((23, 2), (31, 28), (24, 58), 3.4), ((36, 2), (44, 28), (37, 57), 3.3), ((49, 9), (55, 28), (50, 48), 2.4)] if k == 0 else [((56, 5), (33, 17), (3, 19), 2.5), ((58, 18), (35, 30), (2, 33), 3.4), ((56, 32), (35, 43), (6, 46), 3.1), ((49, 46), (34, 53), (16, 55), 2.1)]
    for a, b, c, g in G:
        p = curva([a, b, c], 12); n = len(p) - 1
        for j in range(n): g0, g1 = [g * min(1, (t * 3.2) ** .7) * max(0, 1 - t) ** .60 + .22 for t in (j / n, (j + 1) / n)]; d = np.minimum(d, tramo(X, Y, *p[j], *p[j + 1], g0, g1))
    d = d + .75 * fbm(X, Y, .5, 30 + k, 3); prof = ss(.1, -1.7, d); casc = 2.3 * ss(.15, .75, ruido(X, Y, .22, 8 + k)) + .55; n = fbm(X, Y, .5, 12 + k) * .5 + .5; gy, gx = np.gradient(difu(d, .5), 1.0 / S); luz = ss(-.5, .8, gx * .62 + gy * .78)
    col = mezcla(np.ones(X.shape + (3,)) * hx(0x54403c), hx(0xd8c4a0), luz * (.6 + .5 * n)); col = mezcla(col, hx(0x070409), prof); return cerrar(nombre, col, (d < casc) * 1.0)

# ---------- papeles ----------
def papel(w, h, sem, base=0xd9c494, claro=0xf6ebc6):
    X, Y = grilla(w, h); n = fbm(X, Y, .06, sem) * .5 + .5; d = caja(X, Y, 1, 1, w - 2, h - 2) + .55 * fbm(X, Y, .35, sem + 1, 2) + 1.6 * ss(.72, .95, fbm(X, Y, .14, sem + 2) * .5 + .5); col = mezcla(np.ones(X.shape + (3,)) * hx(base), hx(claro), ss(.2, .8, n)); col = mezcla(col, hx(0x8a5a2c), ss(-5, 0, d) * .45 * (.4 + n)); return X, Y, d, col, n
def pegar(nombre, X, Y, d, col, z, clavos):
    """suma dobleces, clavos y un filo de sombra abajo a la derecha para despegarlo de la pared"""
    w, h = X.shape[1] / S, X.shape[0] / S; so = np.ones(X.shape)
    for i, (cx, cy) in enumerate(clavos): q, zt = tornillo(X, Y, cx, cy, 1.7, 9); col = np.where((q < 0)[..., None], hx(0x6a6c78), col); z = z + 1.4 * zt; so = so * (1 - .6 * ss(1.4, -.4, np.hypot(X - cx - .9, Y - cy - 1.1) - 1.6) * (q > 0))
    c = alumbrar(col, difu(z, .4), .08, 10, so); s = np.maximum(d, -9); k = max(1, int(S)); sh = np.pad(s, ((k, 0), (k, 0)), mode="constant", constant_values=9)[:-k, :-k]; a = (d < 0) | (sh < 0); c = np.where((d < 0)[..., None], c, hx(0x0c0810)); return cerrar(nombre, c, a * 1.0)
def tinta(col, m, c, k=1.0): return mezcla(col, hx(c), sat(m) * k)
def almanaque(nombre):
    w, h = 68, 96; X, Y, d, col, n = papel(w, h, 3); col0 = col
    # estampa: noche de zafra con chimenea, luna y surcos de cania
    m = caja(X, Y, 4, 5, 63, 33); y = (Y - 5) / 28; cie = mezcla(np.ones(col.shape) * hx(0x141a4c), hx(0xc8541c), ss(.30, .80, y + .06 * fbm(X, Y, .08, 6))); cie = mezcla(cie, hx(0xf8c860), ss(.60, .80, y) * ss(26, 4, np.abs(X - 40))); lu = np.maximum(np.hypot(X - 17, Y - 12.5) - 5.0, 3.9 - np.hypot(X - 19.4, Y - 11.6)); cie = tinta(cie, lu < 0, 0xfff0c8)
    hu = np.full(X.shape, 1e9)
    for i in range(6): hu = np.minimum(hu, np.hypot(X - 47 - i * 2.6, (Y - 12.5 + i * .9) * 1.25) - 1.7 - i * .55)
    cie = tinta(cie, ss(.8, -.8, hu + 1.0 * fbm(X, Y, .3, 8)), 0x5a4a6a, .85); ed = np.minimum.reduce([caja(X, Y, 43.5, 13.5, 47.5, 30), caja(X, Y, 42.8, 13, 48.2, 14.6), caja(X, Y, 30, 21, 60, 30), poli(X, Y, [(29, 21.2), (37, 16.5), (45, 21.2)]), poli(X, Y, [(47, 21.2), (54, 17.5), (61, 21.2)])]); cie = tinta(cie, ed < 0, 0x1a1020)
    for x in (33, 38, 51, 56): cie = tinta(cie, caja(X, Y, x, 23.5, x + 2, 26) < 0, 0xffc040)
    ca = Y - 27.2 + 1.6 * np.abs(np.sin(X * .9)) + 1.3 * ruido(X, Y * 0, .5, 3); cie = np.where((ca > 0)[..., None], mezcla(np.ones(col.shape) * hx(0x1c3a1c), hx(0x7a9a34), ss(.2, .9, np.sin(X * 1.8 + Y * .7) * .5 + .5) * ss(34, 27, Y)), cie); col = np.where((m < 0)[..., None], cie, col); col = tinta(col, (np.abs(m) < .5), 0x3a2018)
    # titulo, dias y numeros
    t = caja(X, Y, 4, 36, 63, 47); col = tinta(col, t < 0, 0x9a1c1c); q = palabra(X, Y, "AGOSTO", 24, 38, 7, 1, 1, 1, 33); col = tinta(col, ss(.12, -.12, q), 0xfdf0cc); col = tinta(col, mini(w, h, "1932", 45, 39), 0xfdf0cc)
    for i, c in enumerate("LMMJVSD"): col = tinta(col, mini(w, h, c, 6 + i * 9 - len(MINI[c]) // 10, 50), 0x9a1c1c if i == 6 else 0x2a2038)
    col = tinta(col, caja(X, Y, 4, 56, 63, 57) < 0, 0x2a2038, .6)
    for k in range(1, 32): f, c = (k - 1) // 7, (k - 1) % 7; s = str(k); x = 3 + c * 9 + (3 if len(s) == 1 else 0); col = tinta(col, mini(w, h, s, x, 59 + f * 6), 0xa81c1c if c == 6 else 0x2a2038)
    e = np.hypot((X - 24.6) / 6.6, (Y - 79.6) / 4.7); an = np.arctan2(Y - 79.6, X - 24.6); col = tinta(col, np.abs(e - 1 - .06 * np.sin(an * 2 + 1)) * 5 < .62, 0xd02418)
    z = .5 * ss(1.2, 0, np.abs(Y - 34.5)) * -1 + 1.1 * fbm(X, Y, .05, 5) + 1.0 * ss(0, 3, h - 2 - Y) + .8 * ss(0, 2, -d); col = col * (.9 + .15 * n)[..., None]; return pegar(nombre, X, Y, d, col, z, ((34, 3.2),))
def planilla(nombre):
    w, h = 68, 96; X, Y, d, col, n = papel(w, h, 17, 0xcdb688, 0xf0e4bc); q = palabra(X, Y, "JORNALES", 34, 6, 8, 1, 1, 2, 56)
    for i in range(12): col = tinta(col, np.abs(Y - 18.5 - i * 6.5) < .5, 0x6a80a8, .45)
    col = tinta(col, np.abs(X - 22.5) < .5, 0xb84a3a, .55); col = tinta(col, ss(.12, -.12, q), 0x241a30); G = ["E. SOSA", "R. LUNA", "M. VERA", "J. PAZ", "T. ROJAS", "A. CRUZ", "C. MOYA", "F. NIEVA", "L. PEREA", "P. TOLOZA"]
    for i in range(11):
        y = int(round(19.4 + i * 6.5)); col = tinta(col, mini(w, h, str(1922 + i), 5, y), 0x4a3a48)
        if i < 10: col = tinta(col, mini(w, h, G[i], 25, y), 0x241a30); e = tramo(X, Y, 24, y + 2.6 + .5 * np.sin(i * 2.1), 26 + largo(G[i]) + 1, y + 2.4 - .6 * np.sin(i * 1.7), .5, .62); col = tinta(col, ss(.3, -.3, e), 0xc01c18, .92)
    # el renglon de este anio sigue en blanco, con un dedo marcado
    e = np.hypot((X - 47) / 4.2, (Y - 87) / 5.0); hu = ss(1.05, .85, e) * (.35 + .65 * (np.sin(e * 15 + X * .3) > -.1)); col = tinta(col, hu, 0x2a0c08, 1.0); z = 1.2 * fbm(X, Y, .05, 25) + .8 * ss(0, 2, -d) - .5 * ss(1, 0, np.abs(Y - 49)) - .4 * ss(1, 0, np.abs(X - 40 + Y * .05)); return pegar(nombre, X, Y, d, col, z, ((6, 4), (61, 4.4)))

# ---------- tiza ----------
def tiza(nombre, w, h, trazos, sem, grosor=1.55):
    """trazos: listas de puntos en pixeles; se suavizan, tiemblan y pierden grano como tiza sobre revoque"""
    X, Y = grilla(w, h); xx = X + .7 * ruido(X, Y, .12, sem) + .25 * ruido(X, Y, .5, sem + 1); yy = Y + .7 * ruido(X, Y, .12, sem + 2) + .25 * ruido(X, Y, .5, sem + 3); d = np.full(X.shape, 1e9)
    for i, t in enumerate(trazos):
        g = grosor
        if isinstance(t[0], (int, float)): g, t = t[0], t[1]
        p = curva(t) if len(t) > 2 else [np.array(a, float) for a in t]; n = len(p) - 1
        for j in range(n): d = np.minimum(d, tramo(xx, yy, *p[j], *p[j + 1], g * (1 - .22 * abs(2 * j / n - 1) ** 3), g * (1 - .22 * abs(2 * (j + 1) / n - 1) ** 3)))
    ix, iy = np.floor(X), np.floor(Y); gr = _h(ix, iy, sem + 7) * .55 + (_h(np.floor(ix / 2), np.floor(iy / 2), sem + 8)) * .25 + (fbm(X, Y, .14, sem + 9) * .5 + .5) * .35; dens = ss(.9, -.9, d); a = dens * 1.35 - gr * .62 > .28; polvo = (ss(5.5, .5, d) * .05 > _h(ix, iy, sem + 20)); col = np.ones(X.shape + (3,)) * hx(0xf4ecd6); col = col * (.62 + .42 * _h(ix, iy, sem + 30))[..., None] * (.72 + .28 * ss(.5, -1.0, d))[..., None]; r = cerrar(nombre, col, a * 1.0); po = cerrar(nombre, col * .8, polvo * 1.0); m = (r["alpha"] < .5) & (polvo.reshape(h, S, w, S).mean((1, 3)) > .5); r["alpha"][m] = 1; r["rgb"][m] = (np.array([176, 164, 146])); return r
MANO = {  # letra de mano, en una caja de 1 x 1 (y hacia abajo)
    "P": [[(.10, .02), (.08, 1.0)], [(.08, .06), (.60, .02), (.82, .26), (.58, .50), (.10, .54)]], "O": [[(.50, .02), (.10, .30), (.12, .76), (.50, 1.0), (.88, .72), (.86, .26), (.46, .02)]],
    "R": [[(.10, .02), (.08, 1.0)], [(.08, .06), (.60, .02), (.80, .24), (.56, .46), (.12, .52)], [(.36, .52), (.90, 1.0)]], "A": [[(.02, 1.0), (.46, .0)], [(.46, .0), (.94, 1.0)], [(.18, .64), (.80, .60)]],
    "C": [[(.88, .16), (.52, .0), (.10, .30), (.14, .78), (.54, 1.0), (.92, .84)]], "N": [[(.08, 1.0), (.10, .0)], [(.10, .0), (.86, 1.0)], [(.86, 1.0), (.90, .0)]],
    "B": [[(.10, .0), (.08, 1.0)], [(.08, .04), (.60, .02), (.74, .24), (.52, .46), (.12, .48)], [(.12, .48), (.70, .52), (.86, .76), (.58, 1.0), (.08, 1.0)]], "J": [[(.30, .02), (.94, .0)], [(.70, .02), (.70, .72), (.44, 1.0), (.10, .80)]],
    "E": [[(.12, .02), (.10, 1.0)], [(.12, .02), (.82, .0)], [(.12, .48), (.68, .46)], [(.10, 1.0), (.88, .98)]], "S": [[(.84, .14), (.48, .0), (.14, .22), (.48, .48), (.84, .74), (.50, 1.0), (.10, .86)]], "Á": None}
def escribir(t, x, y, W, H, paso, sube=0):
    o = []
    for i, c in enumerate(t):
        k = "A" if c == "Á" else c; b = y + sube * i
        if k in MANO:
            for tr in MANO[k]: o.append([(x + px * W, b + py * H + (1 if (i + len(o)) % 3 == 0 else 0)) for px, py in tr])
        if c == "Á": o.append([(x + W * .50, b - 3.0), (x + W * .82, b - 8.5)])
        x += paso
    return o
def tizas():
    o = [tiza("d_tiza_flecha", 72, 40, [[(5, 23), (24, 19), (46, 20), (64, 19)], [(46, 6), (56, 12), (66, 19)], [(66, 19), (57, 27), (49, 35)], (1.1, [(8, 27), (26, 23), (44, 24)])], 3, 1.9)]
    pal = []
    for g in (0, 1): x0 = 7 + g * 36; pal += [[(x0 + i * 6.4, 5 + (i * 7 + g * 3) % 4), (x0 + i * 6.4 - 1.2 + (i % 2), 36 - (i * 5 + g) % 4)] for i in range(4)]; pal += [[(x0 - 5, 30 - g * 2), (x0 + 24, 10 + g * 3)]]
    o.append(tiza("d_tiza_diez", 76, 42, pal, 11, 1.7)); o.append(tiza("d_tiza_poraca", 68, 69, escribir("POR", 7, 6, 14, 21, 19, -.6) + escribir("ACÁ", 6, 43, 15, 21, 20, -.5), 21, 1.7)); o.append(tiza("d_tiza_nobajes", 88, 68, escribir("NO", 24, 5, 16, 22, 22, .4) + escribir("BAJES", 5, 36, 13, 22, 16.4, -.4) + [(1.3, [(8, 64), (44, 63), (81, 63)])], 33, 1.7))
    # golondrina en vuelo hacia arriba a la derecha: alas en hoz, cola en horquilla larga
    g = [[(50, 20), (42, 9), (28, 4), (9, 4)], [(9, 4), (24, 11), (34, 19), (39, 29)], [(55, 24), (65, 31), (70, 42), (71, 60)], [(71, 60), (62, 47), (54, 40), (45, 36)], [(50, 20), (53, 14), (59, 13), (61, 18), (55, 24)], (1.2, [(60, 14.5), (66, 11)]), [(39, 29), (27, 38), (8, 43)], [(8, 43), (24, 44), (33, 42)], [(33, 42), (29, 50), (17, 63)], [(17, 63), (34, 53), (45, 36)]]
    g += [(1.0, [(20, 6), (34, 13), (43, 25)]), (1.0, [(31, 7), (41, 14), (47, 23)]), (1.0, [(69, 51), (62, 40), (51, 32)]), (1.0, [(67, 40), (61, 33), (54, 28)]), (1.1, [(53, 21), (56, 22), (58, 19)])]; o.append(tiza("d_tiza_golondrina", 78, 68, g, 45, 1.45)); return o

# ---------- lista completa ----------
H0 = 0xf6ecd0
LISTA = {
    "d_cartel_trapiche": lambda n: cartel(n, "TRAPICHE", 0x1c5a50, H0, 11, v=3),
    "d_cartel_tachos": lambda n: cartel(n, "TACHOS", 0xd09a34, 0x2a1210, 12, v=4, gap=4, maximo=100),
    "d_cartel_calderas": lambda n: cartel(n, "CALDERAS", 0xa8431a, H0, 13, v=3, gasto=1.12),
    "d_cartel_administracion": lambda n: cartel(n, "ADMINISTRACIÓN", 0x1c2c74, 0xf4cf66, 14, v=2, h=2, gap=2, maximo=111, doble=True, gasto=.8, tor=((10, 9.5), (118, 9.5))),
    "d_cartel_sotano": lambda n: cartel(n, "SÓTANO", 0x20202c, H0, 15, v=4, gap=4, maximo=100, gasto=1.2, rasgu=True),
    "d_cartel_balanza": lambda n: cartel(n, "BALANZA", 0xe6d9b4, 0x1c3a86, 16, v=3, gap=3),
    "d_cartel_peligro": lambda n: cartel(n, "PELIGRO", 0xb01418, 0xfff0c0, 27, H=24, y0=8, v=4, h=4, gap=3, maximo=106, chico=False),
    "d_cartel_salida": lambda n: cartel(n, "SALIDA", 0x2c6a2c, H0, 18, v=4, gap=4, maximo=100),
    "d_cartel_canaveral": lambda n: cartel(n, "CAÑAVERAL", 0x5c7a22, 0xfff4cc, 19, v=3, gap=2),
    "d_cartel_cuadrilla": lambda n: cartel(n, "CUADRILLA", 0x5a2420, 0xf4d9a0, 20, v=3, gap=3),
    "d_flecha_izq": lambda n: flecha(n, False), "d_flecha_der": lambda n: flecha(n, True),
    "d_mancha0": lambda n: mancha(n, 0), "d_mancha1": lambda n: mancha(n, 1), "d_mancha2": lambda n: mancha(n, 2), "d_charco0": lambda n: charco(n, 0), "d_charco1": lambda n: charco(n, 1),
    "d_agujero0": lambda n: agujero(n, 0), "d_agujero1": lambda n: agujero(n, 1), "d_quemado": quemado, "d_zarpazo0": lambda n: zarpazo(n, 0), "d_zarpazo1": lambda n: zarpazo(n, 1), "d_almanaque": almanaque, "d_planilla": planilla}
def main():
    solo = sys.argv[sys.argv.index("--solo") + 1].split(",") if "--solo" in sys.argv else None; fr = [f(n) for n, f in LISTA.items() if not solo or n in solo]
    if not solo or any(s.startswith("d_tiza") for s in solo): fr += [t for t in tizas() if not solo or t["frame"] in solo]
    if solo:
        import sprites as SP; out = []
        for f in fr: idx = SP.quantize(f["rgb"], None, alpha=f["alpha"], **Q); idx[f["alpha"] < .5] = 0; ys, xs = np.nonzero(idx); y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1; out.append(dict(frame=f["frame"], rot=0, rots=1, idx=idx[y0:y1, x0:x1], ax=f["ax"] - x0, ay=f["ay"] - y0, weak=[]))
        SP.save(os.path.join(arte.B, "vista", "calcos"), dict(name="calcos", ppu=2), out); print("vista", len(out)); return
    arte.save_sprite2d("calcos", fr, **Q)
Q = dict(dither=.03, contrast=1.08, sharpen=.28, sat=1.1)
if __name__ == "__main__": main()
