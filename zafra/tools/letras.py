"""Pasa la letra Jersey (OFL) a cuadros del atlas en su rejilla exacta de pixeles.
python3 tools/letras.py  -> build/raw/letra10.*, letra15.*, letra20.*
Cada cuadro mide avance+1 de ancho; el ancla esta en la linea de base, a la izquierda. Tonos de la rampa 'hueso' con borde oscuro."""
import os, sys, json
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE); sys.path.insert(0, HERE)
from fontTools.ttLib import TTFont
from fontTools.pens.recordingPen import DecomposingRecordingPen
TEXTO = " !\"#$%&'()*+,-./0123456789:;<=>?ABCDEFGHIJKLMNOPQRSTUVWXYZ[]_abcdefghijklmnopqrstuvwxyz|áéíóúüñÁÉÍÓÚÜÑ¿¡«»·—–“”…°×"
def contornos(gs, g):
    p = DecomposingRecordingPen(gs); gs[g].draw(p); C, c = [], []
    for op, a in p.value:
        if op == "moveTo": c = [a[0]]
        elif op in ("lineTo",): c.append(a[0])
        elif op in ("qCurveTo", "curveTo"): c.append(a[-1])
        elif op in ("closePath", "endPath"):
            if len(c) > 2: C.append(np.array(c, float))
            c = []
    return C
def vueltas(C, x, y):
    w = np.zeros(x.shape, int)
    for c in C:
        d = np.roll(c, -1, 0)
        for (x0, y0), (x1, y1) in zip(c, d):
            if y0 == y1: continue
            s = 1 if y1 > y0 else -1; lo, hi = min(y0, y1), max(y0, y1); m = (y >= lo) & (y < hi); w += np.where(m & (x0 + (y - y0) * (x1 - x0) / (y1 - y0) > x), s, 0)
    return w != 0
def hace(n, g, alto, base):
    f = TTFont(os.path.join(ROOT, "src/fonts/jersey-%d-latin-400-normal.woff2" % n)); gs = f.getGlyphSet(); cm = f.getBestCmap(); hm = f["hmtx"]; shots, arr, faltan = [], {}, []
    for ch in TEXTO:
        if ord(ch) not in cm: faltan.append(ch); continue
        G = cm[ord(ch)]; av = max(2, int(round(hm[G][0] / g))); C = contornos(gs, G); X, Y = np.meshgrid((np.arange(av) + 0.5) * g, (base - np.arange(alto) - 0.5) * g); M = vueltas(C, X, Y) if C else np.zeros((alto, av), bool)
        A = np.zeros((alto + 1, av + 1), np.uint8); B = np.zeros((alto + 3, av + 3), bool); B[1:-2, 1:-2] = M; som = np.zeros_like(B)
        for dy, dx in ((1, 0), (0, 1), (1, 1)): som |= np.roll(np.roll(B, dy, 0), dx, 1)
        A[som[1:-1, 1:-1]] = 1; cap = {10: 10, 15: 15, 20: 20}[n]
        for y in range(alto):
            k = np.clip((base - y) / cap, 0, 1); t = 16 + int(round(9 + 5.4 * k)); A[y, :av][M[y]] = min(31, t)
        i = len(shots); arr["i%d" % i] = A; shots.append(dict(frame="u%d" % ord(ch), rot=0, rots=1, w=av + 1, h=alto + 1, ax=0.0, ay=float(base), off=0, weak=[]))
    m = dict(name="letra%d" % n, ppu=1, shots=shots); arr["meta"] = np.array(json.dumps(m)); d = os.path.join(ROOT, "build/raw"); os.makedirs(d, exist_ok=True); np.savez_compressed(os.path.join(d, "letra%d.idx.npz" % n), **arr); json.dump(m, open(os.path.join(d, "letra%d.json" % n), "w")); print("letra%d" % n, len(shots), "cuadros; faltan", faltan)
if __name__ == "__main__":
    hace(10, 75, 18, 14); hace(15, 50, 26, 20); hace(20, 38, 34, 27)
