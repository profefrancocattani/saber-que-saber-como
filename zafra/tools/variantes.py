"""vista previa de variantes por cambio de rampa.  python3 tools/variantes.py peon salida.png "bagazo:hierro,hueso:cuero" ...   (cuadros 0,1,2,4,20,21)"""
import sys, os; import numpy as np; from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from palette import PAL, RAMPS
N = [r[0] for r in RAMPS]; mod, sal, *vs = sys.argv[1:]; d = np.load(f'build/raw/{mod}.idx.npz', allow_pickle=True); cu = [int(x) for x in os.environ.get('CUADROS', '0,1,2,4,20,21').split(',')]; filas = []
for v in [''] + vs:
    m = np.arange(16); k = np.ones(16)
    for par in filter(None, v.split(',')): a, b, *z = par.split(':'); m[N.index(a)] = N.index(b); k[N.index(a)] = float(z[0]) if z else 1
    f = []
    for c in cu:
        i = d[f'i{c}'].astype(int); q = m[i >> 4] * 16 + np.clip(np.round((i & 15) * k[i >> 4]), 0, 15).astype(int); im = np.where((i > 0)[..., None], PAL[q], np.array([26, 22, 38])).astype(np.uint8); H = np.full((150, 120, 3), (26, 22, 38), np.uint8); h, w = im.shape[:2]; h2, w2 = min(h, 150), min(w, 120); H[150 - h2:, (120 - w2) // 2:(120 - w2) // 2 + w2] = im[h - h2:, (w - w2) // 2:(w - w2) // 2 + w2]; f.append(H)
    filas.append(np.concatenate(f, 1))
Image.fromarray(np.concatenate(filas, 0)).resize((len(cu) * 240, len(filas) * 300), 0).save(sal)
d0 = d[f'i{cu[0]}']; u, n = np.unique(d0[d0 > 0] >> 4, return_counts=True); print({N[a]: int(b) for a, b in zip(u, n)})
