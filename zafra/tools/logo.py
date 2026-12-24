"""Logo de ZAFRA: cañas de azucar cortadas y atadas con alambre, puntas prendidas y un tajo de machete que cruza la palabra.

  python3 tools/logo.py   -> build/pics/LOGO.npz (clave idx, 0 = transparente) y build/hojas/pic_LOGO.png

Mide 164 px de ancho: la portada (src/js/90-main.js) lo muestra al doble con un tope de 330 px, asi que hasta 165 el doble
es exacto y cada pixel queda cuadrado. Cada letra es una lista de cañas (dos puntos, grosor, altura sobre la mesa) y de
ataduras. El tajo no es un dibujo encima: parte el espacio en dos, corre cada mitad a lo largo del corte y deja ver la pulpa."""
import os, sys
from types import SimpleNamespace
import numpy as np
from PIL import Image
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE); sys.path.insert(0, HERE)
import palette as P
from tablero import Relieve, a_paleta, contornea, ix, lin, mezcla, nubes, paso, rampas, ruido
W, H, SS = 164, 64, 6
# tajo: recta por TA y TB, abre LUZ px y corre las mitades CORRE px cada una (arriba a la derecha, abajo a la izquierda)
TA, TB, LUZ, CORRE = (0.0, 47.0), (164.0, 21.0), 0.95, 1.5
SOMBRA = (2, 3)

AMARILLO, DORADO, VERDE, OLIVA, CERA, PULPA, CARBON = (lin(h) for h in ("#d8ae52", "#b98a36", "#7f9a30", "#4d6a22", "#efe2bc", "#fff3d2", "#110807"))
FOCOS = []

def mesa():
    """relieve vacio y coordenadas partidas por el tajo"""
    R = Relieve(W, H, SS); a = np.array(TA); u = np.array(TB) - a; u /= np.linalg.norm(u); n = np.array([-u[1], u[0]])   # n apunta hacia abajo
    d = (R.X - a[0]) * n[0] + (R.Y - a[1]) * n[1]; s = np.where(d < 0, CORRE, -CORRE); q = np.where(d < 0, -LUZ, LUZ) * 0.5
    return R, SimpleNamespace(X=R.X - u[0] * s - n[0] * q, Y=R.Y - u[1] * s - n[1] * q, d=np.abs(d) - LUZ, abajo=d > 0, u=u, n=n, a=a)

def cana(R, G, p0, p1, r, z0=0.0, sem=0, fin="cc", verde=0.5, luz=1.0, comba=0.0, paso_n=None, fase=0.35, humo=6.0):
    """una caña de p0 (raiz) a p1 (punta). fin: que pasa en cada extremo: c corte de machete, q quemado, . recto"""
    p0, p1 = np.array(p0, float), np.array(p1, float); v = p1 - p0; L = np.linalg.norm(v); v /= L; a = (G.X - p0[0]) * v[0] + (G.Y - p0[1]) * v[1]; b = (G.X - p0[0]) * -v[1] + (G.Y - p0[1]) * v[0]
    b = b - comba * 4 * (a / L) * (1 - a / L); paso_n = paso_n or r * 3.9; k = a / paso_n + fase; ent = np.floor(k); f = k - ent; dn = (f - np.where(f > 0.5, 1, 0)) * paso_n   # dn: distancia con signo al nudo mas cercano
    b = b + np.where(ent % 2 == 0, 0.16, -0.16) * r * 0.35; rr = r * (1 + 0.15 * np.exp(-(dn / 0.95) ** 2) - 0.05 * np.sin(np.pi * f)); h = np.sqrt(np.maximum(rr * rr - b * b, 0)); m = h > 0; z = z0 + h
    # piel: amarilla junto al nudo de abajo, verde hacia el de arriba, con vetas a lo largo
    ve = np.clip(paso(0.25, 1.05, f) * 1.1 + 0.35 * nubes(a, b * 3, 0.13, sem + 3) + (verde - 0.5) * 1.6, 0, 1); col = mezcla(mezcla(AMARILLO, DORADO, paso(-0.2, 0.7, nubes(a * 0.35, b * 2.2, 0.7, sem + 9))), mezcla(VERDE, OLIVA, paso(-0.1, 0.8, nubes(a, b * 2, 0.4, sem + 15))), ve) * luz; sp = np.full(a.shape, 0.42)
    # nudo: banda de cera clara, cicatriz oscura y yema que alterna de lado
    ce = np.exp(-((dn + 1.25) / 0.62) ** 2); col = mezcla(col, CERA * luz, np.clip(ce * 0.85, 0, 1)); ci = np.exp(-((dn - 0.05) / 0.52) ** 2); col = mezcla(col, lin("#2b160c"), np.clip(ci * 1.05, 0, 0.94)); sp = sp * (1 - ci)
    lado = np.where(np.round(k) % 2 == 0, 1, -1); ye = ((dn - 1.35) / 1.0) ** 2 + ((b - lado * r * 0.34) / (0.34 * r)) ** 2 < 1; col = np.where(ye[..., None], mezcla(lin("#6b2f14"), lin("#a85a22"), 0.4) * luz, col); z = z + np.where(ye, 0.35, 0)
    em = np.zeros(a.shape)
    # extremos
    for e, (t, q) in enumerate(((a, p0), (L - a, p1))):
        c = fin[e]
        if c == "c":   # tajo oblicuo que muestra la pulpa
            pl = z0 + (t + 0.55 * b * (1 if (sem + e) % 2 else -1)) * 1.15; cara = pl < z; m &= pl > z0 - h; z = np.where(cara, pl, z); rad = np.abs(b) / np.maximum(r, 1e-6); col = np.where(cara[..., None], mezcla(PULPA, lin("#c79a58"), paso(0.62, 0.98, rad) * 0.9 + 0.22 * (ruido(G.X, G.Y, 1.3, sem) > 0.35)), col); sp = np.where(cara, 0.05, sp); em = np.where(cara, 0.30, em)
        elif c == "q":   # punta quemada: carbon, grietas prendidas y brasa en el borde
            co = 0.9 * ruido(b, b * 0 + sem, 0.55, sem + 31) + 0.35 * ruido(G.X, G.Y, 1.1, sem + 33); t2 = t - co; m &= t2 > 0; ne = paso(humo, humo * 0.32, t2 + 1.3 * nubes(a, b * 1.6, 0.4, sem + 41)); col = mezcla(col, CARBON, ne * 0.97); sp = sp * (1 - ne * 0.8); z = z - ne * 0.3
            br = paso(2.1, 0.5, t2 + 0.5 * ruido(G.X, G.Y, 0.9, sem + 47)); gr = (nubes(a, b * 1.3, 0.55, sem + 53) > 0.30) & (t2 < humo * 0.72); cb = mezcla(lin("#c22c08"), lin("#ffb02c"), np.clip(paso(1.6, 0.1, t2), 0, 1)); g = (br > 0.35) | gr; col = np.where(g[..., None], np.where(gr[..., None] & (br <= 0.35)[..., None], lin("#e2470c"), cb), col); em = np.where(g, 1.0, em)
            if e == 0 or e == 1: FOCOS.append((q[0], q[1], z0 + r + 2.5, (1.0, 0.40, 0.09), 13.0, 2.6))
        else: m &= t > 0
    # cara del tajo grande: solo se ve en la mitad de abajo
    kk = 0.30; ca = G.abajo & (G.d < 2 * kk * h) & m; z = np.where(ca, z0 - h + G.d / kk, z); col = np.where(ca[..., None], PULPA, col); em = np.where(ca, 0.42, em); sp = np.where(ca, 0.05, sp)
    R.pon(z, m & (G.d > 0), col, spec=sp, gloss=20, metal=0.0, emit=em)

def atadura(R, G, c, eje, ancho, z0, vueltas=3, sep=1.55, alto=1.6, cola=1, sem=0):
    """alambre: vueltas cruzadas a la caña. eje: direccion de la caña; ancho: medio ancho del atado; cola: lado de la punta retorcida"""
    e = np.array(eje, float); e /= np.linalg.norm(e); a = (G.X - c[0]) * e[0] + (G.Y - c[1]) * e[1]; b = (G.X - c[0]) * -e[1] + (G.Y - c[1]) * e[0]; ar = z0 + alto * np.sqrt(np.clip(1 - (b / ancho) ** 2, 0, 1)); al = lin("#83868f"); ox = lin("#7a3f1c"); m0 = (np.abs(b) < ancho) & (G.d > 0)
    # sombra de la atadura sobre la caña
    R.tine((np.abs(a) < sep * vueltas * 0.5 + 0.9) & (np.abs(b) < ancho + 0.3) & (R.z > z0 - 4), CARBON, 0.72, spec=0.0)
    for i in range(vueltas):
        o = (i - (vueltas - 1) / 2) * sep; q = a - o - 0.10 * b * (1 if i % 2 else 0.4); rw = 0.62; h = np.sqrt(np.maximum(rw * rw - q * q, 0)); R.pon(ar + h, (h > 0) & m0, mezcla(al, ox, paso(0.1, 0.5, ruido(G.X, G.Y, 0.35, sem + i)) * 0.7), spec=1.0, gloss=16, metal=0.6)
    if cola:
        n = np.array([-e[1], e[0]]) * np.sign(cola); s = np.array(c, float) + n * (ancho - 0.3); pts = [s, s + n * 2.0 + e * 1.0, s + n * 3.4 - e * 0.9]
        for u, w in zip(pts[:-1], pts[1:]):
            d = w - u; L = np.linalg.norm(d); d /= L; t = np.clip((G.X - u[0]) * d[0] + (G.Y - u[1]) * d[1], 0, L); q2 = (G.X - u[0] - d[0] * t) ** 2 + (G.Y - u[1] - d[1] * t) ** 2; h = np.sqrt(np.maximum(0.62 ** 2 - q2, 0)); R.pon(z0 + 0.6 + h, (h > 0) & (G.d > 0), al, spec=1.0, gloss=16, metal=0.6)

def letras(R, G):
    """todas las cañas, de atras para adelante. Coordenadas en pixeles finales, antes del tajo"""
    C = lambda *a, **k: cana(R, G, *a, **k); T = lambda *a, **k: atadura(R, G, *a, **k)
    fina = dict(verde=0.95, luz=0.72)   # la caña acompañante: mas fina, verde y en sombra
    # Z
    C((5.5, 17.6), (26.5, 16.6), 2.1, -0.6, 11, "cc", **fina); C((7.0, 50.0), (27.5, 49.6), 2.1, -0.6, 12, "cc", **fina); C((11.8, 55.0), (30.0, 18.5), 2.1, 0.8, 13, "..", **fina)
    C((3.0, 12.9), (31.0, 11.9), 3.0, 0.6, 14, "cq", fase=0.55); C((2.6, 54.6), (30.8, 54.0), 3.0, 0.6, 15, "qc", fase=0.2); C((7.0, 54.8), (26.4, 13.0), 3.0, 2.2, 16, "cc", fase=0.1, comba=0.4)
    T((24.8, 15.0), (1, -0.1), 6.0, 3.4, sem=1, cola=-1); T((9.6, 52.0), (1, 0), 6.0, 3.4, sem=2, cola=1)
    # A y A
    for x, s in ((47.6, 20), (140.0, 50)):
        C((x - 8.0, 57.6), (x + 1.2, 21.0), 2.1, -0.4, s + 1, "cc", **fina); C((x + 17.6, 57.4), (x + 6.0, 19.0), 2.1, -0.4, s + 2, "cc", **fina)
        C((x - 9.6, 43.6), (x + 12.0, 42.8), 2.5, 0.4, s + 3, "cc", verde=0.4, fase=0.3); C((x - 12.8, 57.8), (x + 2.6, 4.6), 3.0, 1.0, s + 4, "cq", fase=0.45); C((x + 13.2, 57.8), (x - 2.4, 5.4), 3.0, 3.0, s + 5, "cq", fase=0.15)
        T((x + 0.2, 13.0), (0, 1), 6.0, 5.2, vueltas=4, sem=s, cola=1)
    # F
    C((79.0, 57.8), (79.2, 17.0), 2.1, -0.4, 31, "cc", **fina); C((77.0, 17.0), (92.0, 16.2), 2.1, -0.6, 32, "cc", **fina); C((70.8, 12.6), (94.4, 11.4), 3.0, 0.5, 33, "cq", fase=0.6); C((72.0, 32.4), (89.4, 31.6), 2.7, 0.5, 34, "cc", fase=0.35, verde=0.4); C((74.6, 58.0), (74.2, 5.0), 3.0, 2.0, 35, "cq", fase=0.25)
    T((76.2, 14.0), (0, 1), 6.2, 4.2, sem=31, cola=-1); T((76.2, 31.8), (0, 1), 5.6, 4.0, vueltas=2, sem=32, cola=-1)
    # R
    C((102.6, 57.8), (102.8, 17.0), 2.1, -0.4, 41, "cc", **fina); C((113.4, 34.0), (126.2, 56.8), 2.1, -0.4, 46, ".c", **fina); C((94.6, 12.8), (118.6, 12.2), 2.9, 0.5, 42, "cc", fase=0.5); C((117.2, 8.0), (118.0, 35.0), 2.8, 1.4, 43, "qc", fase=0.3, verde=0.4); C((96.0, 33.4), (121.0, 32.4), 2.7, 0.4, 44, "cc", fase=0.7)
    C((105.8, 31.0), (120.8, 57.8), 3.0, 1.6, 47, ".c", fase=0.2); C((98.2, 58.0), (98.4, 5.4), 3.0, 2.0, 45, "cq", fase=0.4); T((100.4, 14.0), (0, 1), 6.2, 4.2, sem=41, cola=-1); T((106.0, 33.0), (1, 0), 4.6, 4.6, sem=42, cola=1)

def chispas(idx):
    """brasas sueltas que suben de las puntas"""
    for x, y, t in [(34, 6, 11), (33, 3, 7), (52, 1, 9), (48, 2, 12), (76, 1, 11), (97, 7, 10), (100, 1, 9), (120, 3, 11), (144, 1, 12), (138, 2, 8), (2, 48, 9)]:
        if 0 <= y < H and 0 <= x < W and not idx[y, x]: idx[y, x] = ix("brasa", t)

def logo():
    FOCOS.clear(); R, G = mesa(); letras(R, G)
    # los focos de brasa se corren con su mitad
    fo = []
    for (x, y, h, c, rad, k) in FOCOS: s = CORRE if (np.array([x, y]) - G.a) @ G.n < 0 else -CORRE; fo.append((x + G.u[0] * s, y + G.u[1] * s, h, c, rad, k))
    R.luz(focos=fo, exp=1.12, borde=0.55, sombra=8.0, dir=(-0.42, 0.72, 0.58)); rgb, al, em = R.baja()
    idx = a_paleta(rgb, al, em, normal=np.concatenate([rampas("bagazo", desde=1), rampas("canaveral", desde=2), rampas("hueso", desde=9), rampas("cuero", desde=2, hasta=11), rampas("melaza", desde=0, hasta=9), rampas("hierro", desde=4)]), dither=0.0, sharpen=0.5, contrast=1.16, sat=1.10)
    return termina(idx)

def termina(idx):
    """contorno oscuro de 1 px y sombra maciza corrida"""
    o = contornea(idx, ix("melaza", 0), diag=True); m = o > 0; s = np.zeros_like(m); dx, dy = SOMBRA
    for k in range(1, max(dx, dy) + 1): x, y = min(k, dx), min(k, dy); s[y:, x:] |= m[:H - y, :W - x]
    o[s & ~m] = ix("noche", 0); chispas(o); return o

def hoja(idx, sal=None, k=3, fondo=None):
    f = np.zeros((H + 24, W + 24, 3), np.uint8); f[:] = P.PAL[ix("noche", 4)] if fondo is None else fondo; r = f[12:12 + H, 12:12 + W]; r[idx > 0] = P.PAL[idx][idx > 0]; im = Image.fromarray(f); im = im.resize((im.width * k, im.height * k), 0); im.save(sal or os.path.join(ROOT, "build/hojas/pic_LOGO.png")); return im.size

if __name__ == "__main__":
    i = logo(); np.savez_compressed(os.path.join(ROOT, "build/pics/LOGO.npz"), idx=i); print("LOGO", i.shape, i.dtype, "hoja", hoja(i))
