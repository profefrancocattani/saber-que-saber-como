"""Junta sprites, texturas e imagenes en pocos archivos comprimidos para src/assets/.

  spr.bin   pixeles de todos los cuadros, uno detras de otro (zlib)
  tex.bin   capas de 128x128 (zlib)
  pics.bin  imagenes completas: cielos, titulo, etc. (zlib)
  lut.bin   tablas RGB 5-5-5 -> indice, una para tonos comunes y otra para los de brillo pleno (zlib)
  meta.json posiciones en las paginas de 2048x2048, anclas, puntos debiles, medidas
"""
import os, sys, json, glob, zlib
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE); sys.path.insert(0, HERE)
import palette as P
B = os.path.join(ROOT, "build"); A = os.path.join(ROOT, "src", "assets"); PAG = 2048

class Estante:
    """empaquetado por linea de horizonte (skyline), con celdas multiplo de 4"""
    def __init__(s): s.sky = [(0, 0, PAG)]
    def lugar(s, w, h):
        mejor = None
        for i, (x, y, l) in enumerate(s.sky):
            if x + w > PAG: continue
            j, falta, top, desp = i, w, 0, 0
            while falta > 0 and j < len(s.sky): top = max(top, s.sky[j][1]); falta -= s.sky[j][2]; j += 1
            if falta > 0 or top + h > PAG: continue
            k, falta = i, w
            while falta > 0: desp += (top - s.sky[k][1]) * min(falta, s.sky[k][2]); falta -= s.sky[k][2]; k += 1
            c = (top + h, desp, x)
            if mejor is None or c < mejor[0]: mejor = (c, x, top)
        return mejor
    def pon(s, x, y, w, h):
        n = []
        for a, b, l in s.sky:
            if a + l <= x or a >= x + w: n.append((a, b, l)); continue
            if a < x: n.append((a, b, x - a))
            if a + l > x + w: n.append((x + w, b, a + l - x - w))
        n.append((x, y + h, w)); n.sort(); r = []
        for a, b, l in n:
            if r and r[-1][1] == b and r[-1][0] + r[-1][2] == a: r[-1] = (r[-1][0], b, r[-1][2] + l)
            else: r.append((a, b, l))
        s.sky = r

def lut():
    g = (np.arange(32) * 255 / 31.0); c = np.stack(np.meshgrid(g, g, g, indexing="ij"), -1).reshape(-1, 3); lab = P.oklab(c); out = []
    for idxs in (P.NORMAL, P.BRIGHT):
        q = P.PAL_LAB[idxs]; o = np.zeros(len(lab), np.uint8)
        for i in range(0, len(lab), 4096): d = lab[i:i+4096][:, None] - q[None]; o[i:i+4096] = idxs[np.argmin(d[..., 0]**2 + 2.0 * d[..., 1]**2 + 2.0 * d[..., 2]**2, 1)]
        out.append(o)
    return np.concatenate(out)

# puntos flojos que se ven solo en algunos cuadros de esa vista y titilarian al caminar: se dan por tapados
TAPADOS = {("viuda", 3, "rostro")}
def sprites():
    imgs, pix, clave, spr = [], [], {}, {}
    for f in sorted(glob.glob(os.path.join(B, "raw", "*.idx.npz"))):
        z = np.load(f); meta = json.loads(str(z["meta"])); ids = []; fr = {}
        for i, s in enumerate(meta["shots"]):
            a = z["i%d" % i]; k = (a.shape, a.tobytes())
            if k not in clave: clave[k] = len(pix); pix.append(a)
            w = []
            for q in s["weak"]:
                if (meta["name"], s["rot"], q["id"]) in TAPADOS: q["vis"] = 0
                if q["id"] not in ids: ids.append(q["id"])
                w += [ids.index(q["id"]), round(q["x"], 1), round(q["y"], 1), round(q["r"], 1), 1 if q["vis"] else 0]
            r = [clave[k], round(s["ax"], 1), round(s["ay"], 1)]; fr.setdefault(s["frame"], {})[s["rot"]] = r + ([w] if w else [])
        for n, d in fr.items():
            rots = max(d) + 1
            if rots > 1 and sorted(d) != list(range(rots)): raise SystemExit("%s %s: faltan rotaciones %s" % (meta["name"], n, sorted(d)))
            fr[n] = [d[i] for i in sorted(d)]
        spr[meta["name"]] = dict(p=meta["ppu"], w=ids, f=fr)
    orden = sorted(range(len(pix)), key=lambda i: (-pix[i].shape[0], -pix[i].shape[1])); pags = []; pos = [None] * len(pix)
    for i in orden:
        h, w = pix[i].shape; W, H = (w + 2 + 3) // 4 * 4, (h + 2 + 3) // 4 * 4
        if W > PAG or H > PAG: raise SystemExit("cuadro demasiado grande %s" % (pix[i].shape,))
        for n, p in enumerate(pags + [None]):
            if p is None: p = Estante(); pags.append(p)
            m = p.lugar(W, H)
            if m: p.pon(m[1], m[2], W, H); pos[i] = (n, m[1] + 1, m[2] + 1, w, h); break
    img = [v for q in pos for v in q]; return spr, img, len(pags), b"".join(a.tobytes() for a in pix)

def texturas():
    capas, tex = [], {}
    for f in sorted(glob.glob(os.path.join(B, "tex", "*.npz"))):
        z = np.load(f); a = z["idx"]; m = json.loads(str(z["meta"])); n = m["name"]
        if n != n.upper(): continue
        h, w = a.shape; tex[n] = [len(capas), w, h, 1 if m.get("mask") else 0]
        for y in range(0, h, 128):
            for x in range(0, w, 128): capas.append(a[y:y+128, x:x+128])
    return tex, b"".join(c.tobytes() for c in capas), len(capas)

def imagenes():
    pics, out, off = {}, [], 0
    for f in sorted(glob.glob(os.path.join(B, "pics", "*.npz"))):
        a = np.load(f)["idx"]; n = os.path.basename(f)[:-4]; pics[n] = [off, a.shape[1], a.shape[0]]; off += a.size; out.append(a.tobytes())
    return pics, b"".join(out)

def main():
    os.makedirs(A, exist_ok=True); spr, img, npag, ps = sprites(); tex, pt, ncap = texturas(); pics, pp = imagenes(); tam = {}
    for n, d in (("spr", ps), ("tex", pt), ("pics", pp), ("lut", lut().tobytes())):
        z = zlib.compress(d, 9); open(os.path.join(A, n + ".bin"), "wb").write(z); tam[n] = (len(d), len(z))
    json.dump(dict(pag=npag, capas=ncap, largo={k: v[0] for k, v in tam.items()}, img=img, spr=spr, tex=tex, pics=pics), open(os.path.join(A, "meta.json"), "w"), separators=(",", ":"))
    P.PAL.astype(np.uint8).tofile(os.path.join(A, "palette.bin")) if not os.path.exists(os.path.join(A, "palette.bin")) else None
    tot = sum(v[1] for v in tam.values()); print("%d sprites, %d cuadros, %d paginas; %d texturas en %d capas; %d imagenes" % (len(spr), len(img) // 5, npag, len(tex), ncap, len(pics)))
    for k, v in tam.items(): print("  %-5s %9d -> %8d" % (k, v[0], v[1]))
    print("  meta  %d bytes; total comprimido %.2f MB, en base64 %.2f MB" % (os.path.getsize(os.path.join(A, "meta.json")), tot / 1e6, tot * 4 / 3 / 1e6))

if __name__ == "__main__": main()
