"""Logo de ZAFRA: cañas de azucar cortadas y atadas con alambre, puntas prendidas y un tajo de machete que cruza la palabra.

  python3 tools/logo.py   -> build/pics/LOGO.npz (clave idx, 0 = transparente) y build/hojas/pic_LOGO.png

Mide 164 px de ancho: la portada (src/js/90-main.js) lo muestra al doble con un tope de 330 px, asi que hasta 165 el doble
es exacto y cada pixel queda cuadrado. Cada letra es una lista de cañas (dos puntos, grosor, altura sobre la mesa), hojas y
ataduras; el trazo grueso lleva dos cañas y el fino una. El tajo no es un dibujo encima: parte el espacio en dos, corre cada
mitad a lo largo del corte y deja ver la pulpa."""
import os, sys
from types import SimpleNamespace
import numpy as np
from PIL import Image
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE); sys.path.insert(0, HERE)
import palette as P
from tablero import Relieve, a_paleta, contornea, ix, lin, mezcla, nubes, paso, rampas, ruido
W, H, SS = 164, 64, 6
# tajo: recta por TA y TB, abre LUZ px a cada lado y corre las mitades CORRE px (la de arriba en el sentido TA -> TB)
TA, TB, LUZ, CORRE = (0.0, 45.0), (164.0, 20.4), 0.95, 1.5
SOMBRA = (2, 3)
AMARILLO, DORADO, VERDE, OLIVA, CERA, PULPA, CARBON = (lin(h) for h in ("#c4933c", "#996826", "#74832c", "#3f521d", "#dcca9c", "#fff0cc", "#0d0607"))
FOCOS = []

def mesa():
    """relieve vacio y coordenadas partidas por el tajo"""
    R = Relieve(W, H, SS); a = np.array(TA); u = np.array(TB) - a; u /= np.linalg.norm(u); n = np.array([-u[1], u[0]])   # n apunta hacia abajo
    d = (R.X - a[0]) * n[0] + (R.Y - a[1]) * n[1]; s = np.where(d < 0, CORRE, -CORRE); q = np.where(d < 0, -LUZ, LUZ) * 0.5
    return R, SimpleNamespace(X=R.X - u[0] * s - n[0] * q, Y=R.Y - u[1] * s - n[1] * q, d=np.abs(d) - LUZ, abajo=d > 0, u=u, n=n, a=a)
def ventana(p, margen):
    """recorte que cubre los puntos p, para no trabajar sobre toda la imagen"""
    p = np.array(p, float); x0, y0 = p.min(0) - margen; x1, y1 = p.max(0) + margen; f = lambda v, t: int(np.clip(v * SS, 0, t * SS)); return slice(f(y0, H), f(y1, H)), slice(f(x0, W), f(x1, W))
def pon(R, sl, z, m, col, spec, gloss, metal, emit):
    zz = R.z[sl]; g = m & (z > zz); zz[g] = z[g]; R.col[sl][g] = col[g] if np.ndim(col) == 3 else col
    for a, v in ((R.spec, spec), (R.gloss, gloss), (R.metal, metal), (R.emit, emit)): a[sl][g] = v[g] if np.ndim(v) else v

def cana(R, G, p0, p1, r, z0=0.0, sem=0, fin="cc", verde=0.3, luz=1.0, comba=0.0, tramo=None, fase=0.35, humo=8.0, lisa=False):
    """una caña de p0 (raiz) a p1 (punta). fin: que pasa en cada extremo: c corte de machete, q quemado, . recto. lisa: sin vetas ni yemas"""
    p0, p1 = np.array(p0, float), np.array(p1, float); sl = ventana([p0, p1], r + 5); X, Y, D = G.X[sl], G.Y[sl], G.d[sl]; v = p1 - p0; L = np.linalg.norm(v); v /= L; a = (X - p0[0]) * v[0] + (Y - p0[1]) * v[1]; b = (X - p0[0]) * -v[1] + (Y - p0[1]) * v[0]
    b = b - comba * 4 * (a / L) * (1 - a / L); tramo = tramo or r * 3.7; k = a / tramo + fase; ent = np.floor(k); f = k - ent; dn = (f - (f > 0.5)) * tramo   # dn: distancia con signo al nudo mas cercano
    b = b + np.where(ent % 2 == 0, 0.06, -0.06) * r; rr = r * (1 + 0.16 * np.exp(-(dn / 0.9) ** 2) - 0.06 * np.sin(np.pi * f)); h = np.sqrt(np.maximum(rr * rr - b * b, 0)); m = h > 0; z = z0 + h
    # piel: amarilla junto al nudo de abajo, verde hacia el de arriba, con vetas a lo largo
    ve = np.clip(paso(0.3, 1.1, f) * 1.0 + 0.4 * nubes(a, b * 3, 0.13, sem + 3) + (verde - 0.5) * 1.7, 0, 1) if not lisa else np.ones(a.shape); col = mezcla(mezcla(AMARILLO, DORADO, paso(-0.2, 0.7, nubes(a * 0.35, b * 2.2, 0.7, sem + 9))), mezcla(VERDE, OLIVA, paso(-0.1, 0.8, nubes(a, b * 2, 0.4, sem + 15))), ve) * luz; sp = np.full(a.shape, 0.40)
    # nudo: banda de cera clara, cicatriz oscura y yema que alterna de lado
    ce = np.exp(-((dn + 1.2) / 0.55) ** 2); col = mezcla(col, CERA * luz, ce * (0.35 if lisa else 0.75)); ci = np.exp(-((dn - 0.1) / 0.55) ** 2); col = mezcla(col, lin("#1e0e08"), np.clip(ci * 1.08, 0, 0.96)); sp = sp * (1 - ci)
    lado = np.where(np.round(k) % 2 == 0, 1, -1); ye = ((dn - 1.5) / 1.0) ** 2 + ((b - lado * r * 0.30) / (0.36 * r)) ** 2 < (0 if lisa else 1); col = np.where(ye[..., None], lin("#6e2f16") * luz, col); z = z + np.where(ye, 0.35, 0); em = np.zeros(a.shape)
    for e, (t, q) in enumerate(((a, p0), (L - a, p1))):
        if fin[e] == "c":   # corte oblicuo que muestra la pulpa
            pl = z0 + (t + 0.5 * b * (1 if (sem + e) % 2 else -1)) * 1.1; cara = pl < z; m &= pl > z0 - h * 0.9; z = np.where(cara, pl, z); rad = np.abs(b) / r; col = np.where(cara[..., None], mezcla(lin("#f3d99c") * 1.25, lin("#9a642c"), np.clip(paso(0.62, 0.92, rad) + 0.30 * (ruido(X, Y, 1.3, sem) > 0.45), 0, 1)) * (0.35 + 0.65 * luz), col); sp = np.where(cara, 0.03, sp); em = np.where(cara, 0.40, em)
        elif fin[e] == "q":   # punta quemada: carbon, grietas prendidas y brasa en el borde
            co = 1.1 * ruido(b, b * 0 + sem, 0.6, sem + 31) + 0.35 * ruido(X, Y, 1.1, sem + 33); t2 = t - co; m &= t2 > 0; ne = paso(humo, humo * 0.45, t2 + 1.6 * nubes(a, b * 1.6, 0.4, sem + 41)); col = mezcla(col, CARBON, ne * 0.98); sp = sp * (1 - ne * 0.7); z = z - ne * 0.25
            br = t2 + 0.6 * ruido(X, Y, 0.9, sem + 47); gr = (np.abs(nubes(a, b * 1.2, 0.42, sem + 53)) < 0.035) & (t2 < humo * 0.45) & (h > 0.45 * r); g = (br < 1.5) | gr; col = np.where(g[..., None], np.where((br < 1.5)[..., None], mezcla(lin("#ffb630"), lin("#e8480c"), paso(0.2, 1.3, br)), lin("#d63a08")), col); em = np.where(g, 1.0, em); FOCOS.append((q[0], q[1], z0 + r + 2.5, (1.0, 0.36, 0.07), 14.0, 2.4))
        else: m &= t > 0
    kk = 0.28; ca = G.abajo[sl] & (D < 2 * kk * h) & m; z = np.where(ca, z0 - h + D / kk, z); col = np.where(ca[..., None], PULPA, col); em = np.where(ca, 0.42, em); sp = np.where(ca, 0.03, sp)   # cara del tajo grande
    pon(R, sl, z, m & (D > 0), col, sp, 18, 0.0, em)

def atadura(R, G, c, eje, ancho, z0, vueltas=3, sep=1.5, alto=1.6, cola=1, sem=0):
    """alambre cruzado a la caña. eje: direccion de la caña; ancho: medio ancho del atado; cola: lado de la punta retorcida"""
    e = np.array(eje, float); e /= np.linalg.norm(e); sl = ventana([c], ancho + 7); X, Y, D = G.X[sl], G.Y[sl], G.d[sl]; a = (X - c[0]) * e[0] + (Y - c[1]) * e[1]; b = (X - c[0]) * -e[1] + (Y - c[1]) * e[0]; ar = z0 + alto * np.sqrt(np.clip(1 - (b / ancho) ** 2, 0, 1)); al = lin("#5a5d68"); ox = lin("#6b3014")
    g = (np.abs(a) < sep * vueltas * 0.5 + 0.8) & (np.abs(b) < ancho + 0.3) & (R.z[sl] > z0 - 5); R.col[sl][g] = R.col[sl][g] * 0.25 + CARBON * 0.75; R.spec[sl][g] = 0; R.emit[sl][g] = 0
    for i in range(vueltas):
        o = (i - (vueltas - 1) / 2) * sep; q = a - o - 0.12 * b; rw = 0.60; h = np.sqrt(np.maximum(rw * rw - q * q, 0)); pon(R, sl, ar + h, (h > 0) & (np.abs(b) < ancho) & (D > 0), mezcla(al, ox, paso(0.0, 0.5, ruido(X, Y, 0.35, sem + i)) * 0.75), 0.8, 14, 0.5, 0.0)
    if cola:
        n = np.array([-e[1], e[0]]) * np.sign(cola); s = np.array(c, float) + n * (ancho - 0.3); pts = [s, s + n * 1.9 + e * 1.1, s + n * 3.2 - e * 0.8]
        for u, w in zip(pts[:-1], pts[1:]): d = w - u; L = np.linalg.norm(d); d /= L; t = np.clip((X - u[0]) * d[0] + (Y - u[1]) * d[1], 0, L); q2 = (X - u[0] - d[0] * t) ** 2 + (Y - u[1] - d[1] * t) ** 2; h = np.sqrt(np.maximum(0.60 ** 2 - q2, 0)); pon(R, sl, z0 + 0.6 + h, (h > 0) & (D > 0), al * 1.2, 0.8, 14, 0.5, 0.0)

def hoja_cana(R, G, p0, p1, p2, ancho, z0=-4.0, sem=0, seca=0.6, luz=1.0):
    """hoja: curva de tres puntos, doblada en dos aguas por la nervadura, con la punta chamuscada"""
    P0, P1, P2 = (np.array(p, float) for p in (p0, p1, p2)); sl = ventana([p0, p1, p2], ancho + 2); X, Y, D = G.X[sl], G.Y[sl], G.d[sl]; T = np.linspace(0, 1, 25); C = ((1 - T) ** 2)[:, None] * P0 + (2 * T * (1 - T))[:, None] * P1 + (T ** 2)[:, None] * P2; mejor = np.full(X.shape, 1e9); tt = np.zeros(X.shape); ss = np.zeros(X.shape)
    for i in range(24): d = C[i + 1] - C[i]; L = np.linalg.norm(d); d /= L; t = np.clip((X - C[i][0]) * d[0] + (Y - C[i][1]) * d[1], 0, L); ex, ey = X - C[i][0] - d[0] * t, Y - C[i][1] - d[1] * t; q = np.hypot(ex, ey); g = q < mejor; mejor[g] = q[g]; tt[g] = (i + (t / L)[g]) / 24; ss[g] = (ex * -d[1] + ey * d[0])[g]
    w = ancho * np.minimum(1, 0.55 + tt * 3) * np.clip(1 - tt, 0, 1) ** 0.55; m = (mejor < w) & (D > 0); col = mezcla(mezcla(OLIVA * 1.25, VERDE, 0.5 + 0.5 * ruido(tt * 30, ss * 3, 0.6, sem)), lin("#8f6a2c"), paso(0.35, 0.85, tt + 0.3 * (seca - 0.5) + 0.25 * nubes(X, Y, 0.3, sem + 2)))
    col = mezcla(col, CARBON, paso(0.80, 0.97, tt)) * luz; pon(R, sl, z0 + 1.3 * (1 - mejor / np.maximum(w, 1e-6)) * np.minimum(w, 1.4), m, col, 0.2, 10, 0.0, 0.0)

def letras(R, G):
    """todas las piezas. Coordenadas en pixeles finales, antes del tajo"""
    C = lambda *a, **k: cana(R, G, *a, **k); T = lambda *a, **k: atadura(R, G, *a, **k); F = lambda *a, **k: hoja_cana(R, G, *a, **k); fina = dict(luz=0.80, lisa=True, tramo=10.5)
    # Z
    x = 5.0; C((x + 11.0, 54.0), (x + 26.2, 17.0), 2.2, -0.4, 13, "..", **fina); C((x + 1.4, 13.2), (x + 26.0, 12.0), 3.1, 0.6, 14, "cq", fase=0.55); C((x + 0.8, 54.2), (x + 24.2, 53.6), 3.1, 0.4, 15, "cc", fase=0.2); C((x + 5.4, 53.8), (x + 22.0, 12.6), 3.0, 2.2, 16, "..", fase=0.1)
    T((x + 21.0, 14.6), (1, -0.15), 5.0, 3.6, sem=1, cola=-1); T((x + 6.6, 51.6), (1, 0.1), 5.2, 3.6, sem=2, cola=1)
    # A y A: el trazo derecho lleva la caña verde, que todavia tiene su hoja
    for x, s, k in ((48.4, 20, 1.0), (141.0, 50, 1.1)):
        F((x + 4.6, 19.0), (x + 12.5 * k, -3.0), (x + 17.0 * k, 25.0), 2.1, sem=s + 9); C((x + 15.6, 56.4), (x + 4.8, 18.0), 2.2, -0.2, s + 2, "c.", **fina); C((x - 8.0, 44.6), (x + 8.0, 44.0), 2.5, 0.2, s + 3, "..", tramo=22, fase=0.12, luz=0.88); C((x - 11.2, 56.6), (x + 4.4, 4.0), 3.0, 1.0, s + 4, "cq", fase=0.45); C((x + 11.2, 56.6), (x - 4.2, 7.0), 3.0, 3.0, s + 5, "cq", fase=0.15); T((x + 0.1, 19.6), (0, 1), 5.2, 5.4, sem=s, cola=-1)
    # F
    x = 69.6; C((x + 8.2, 56.2), (x + 8.0, 16.0), 2.2, -0.2, 31, "c.", **fina); C((x + 1.0, 13.2), (x + 20.8, 12.0), 3.0, 0.5, 33, "cq", fase=0.6); C((x + 3.0, 27.6), (x + 16.4, 26.8), 2.7, 0.5, 34, ".c", fase=0.05, tramo=11, luz=0.92); C((x + 3.7, 56.6), (x + 3.4, 4.0), 3.0, 2.0, 35, "cq", fase=0.25); T((x + 4.8, 14.4), (0, 1), 5.4, 4.0, sem=31, cola=-1)
    # R
    x = 95.0; C((x + 8.2, 56.2), (x + 8.0, 16.0), 2.2, -0.2, 41, "c.", **fina); C((x + 14.8, 35.0), (x + 26.2, 55.8), 2.2, -0.2, 46, ".c", **fina); C((x + 1.4, 13.0), (x + 19.0, 12.4), 2.9, 0.5, 42, "c.", fase=0.5); C((x + 3.0, 34.6), (x + 19.4, 34.2), 2.7, 0.4, 44, "..", fase=0.3, tramo=20, luz=0.9); C((x + 9.0, 32.0), (x + 21.6, 56.6), 3.0, 1.0, 47, ".c", fase=0.2); C((x + 19.8, 37.2), (x + 19.6, 6.4), 2.8, 1.8, 43, ".q", fase=0.62)
    C((x + 3.7, 56.6), (x + 3.4, 4.4), 3.0, 2.0, 45, "cq", fase=0.4); T((x + 4.8, 14.4), (0, 1), 5.4, 4.0, sem=41, cola=-1)

def chispas(idx):
    """brasas sueltas que suben de las puntas"""
    for x, y, t in [(34, 4, 11), (36, 1, 7), (54, 1, 9), (47, 0, 12), (76, 1, 11), (92, 6, 10), (102, 1, 9), (117, 2, 11), (146, 1, 12), (137, 0, 8)]:
        if 0 <= y < H and 0 <= x < W and not idx[y, x]: idx[y, x] = ix("brasa", t)

def logo():
    FOCOS.clear(); R, G = mesa(); letras(R, G); fo = []
    for (x, y, h, c, rad, k) in FOCOS: s = CORRE if (np.array([x, y]) - G.a) @ G.n < 0 else -CORRE; fo.append((x + G.u[0] * s, y + G.u[1] * s, h, c, rad, k))   # los focos se corren con su mitad
    R.luz(focos=fo, exp=1.10, borde=0.60, sombra=8.0, dir=(-0.58, 0.62, 0.54)); rgb, al, em = R.baja()
    idx = a_paleta(rgb, al, em, normal=np.concatenate([rampas("bagazo", desde=1), rampas("canaveral", desde=2, hasta=13), rampas("hueso", desde=11), rampas("cuero", desde=2, hasta=11), rampas("melaza", desde=0, hasta=10), rampas("oxido", desde=6, hasta=12), rampas("hierro", desde=4, hasta=13)]), dither=0.0, sharpen=0.5, contrast=1.16, sat=1.10)
    return termina(idx)

def termina(idx):
    """contorno oscuro de 1 px y sombra maciza corrida"""
    o = contornea(idx, ix("melaza", 0), diag=True); m = o > 0; s = np.zeros_like(m); dx, dy = SOMBRA
    for k in range(1, max(dx, dy) + 1): x, y = min(k, dx), min(k, dy); s[y:, x:] |= m[:H - y, :W - x]
    o[s & ~m] = ix("noche", 0); chispas(o); return o
def rastro(idx, sobre=False):
    """el paso del filo: una linea fria entre las letras que une los cortes, apagada a la izquierda y viva a la salida"""
    o = idx.copy(); nada = lambda v: v in (0, ix("noche", 0), ix("melaza", 0))
    for x in range(1, W):
        y = TA[1] + (x + 0.5) * (TB[1] - TA[1]) / (TB[0] - TA[0]); j = int(y); letra = any(not nada(idx[q, x]) for q in range(max(0, j - 3), min(H, j + 4)))
        if letra and not sobre: continue
        t = 5 + 9 * (x / W) ** 0.8 + 1.5 * np.sin(x * 0.9)
        if nada(o[j, x]): o[j, x] = ix("noche", int(np.clip(t, 4, 15)))
    return o

def hoja(idx, sal=None, k=3, fondo=None):
    f = np.zeros((H + 24, W + 24, 3), np.uint8); f[:] = P.PAL[ix("noche", 4)] if fondo is None else fondo; r = f[12:12 + H, 12:12 + W]; r[idx > 0] = P.PAL[idx][idx > 0]; im = Image.fromarray(f); im = im.resize((im.width * k, im.height * k), 0); im.save(sal or os.path.join(ROOT, "build/hojas/pic_LOGO.png")); return im.size

if __name__ == "__main__":
    i = logo(); np.savez_compressed(os.path.join(ROOT, "build/pics/LOGO.npz"), idx=i); print("LOGO", i.shape, i.dtype, "hoja", hoja(i))
