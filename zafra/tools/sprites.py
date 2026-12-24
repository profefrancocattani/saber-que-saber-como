"""Convierte la salida de los modelos SDF (.raw + .json) en sprites con la paleta del juego.

  python3 tools/sprites.py DIR/nombre [--sheet hoja.png] [--scale 3] [--bg claro|oscuro]
      Cuantiza y escribe DIR/nombre.idx.npz (indices, ancla y puntos debiles). Con --sheet arma la hoja de contacto.

Los pixeles que emiten luz usan solo las rampas de brillo pleno (brasa, luzmala). El resto usa las otras 14.
"""
import sys, os, json, argparse
import numpy as np
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import palette as P

BAYER = np.array([[0,8,2,10],[12,4,14,6],[3,11,1,9],[15,7,13,5]]) / 16.0 - 0.47

def quantize(rgb, emit=None, dither=0.035, sharpen=0.35, contrast=1.08, sat=1.12, alpha=None, normal=P.NORMAL, bright=P.BRIGHT):
    """rgb: HxWx3 uint8. emit: mascara 0..255. Devuelve HxW uint8 con indices de paleta."""
    h, w = rgb.shape[:2]
    lab = P.oklab(rgb.astype(float))
    if sharpen > 0:
        a = np.ones((h, w)) if alpha is None else (alpha > 0.5).astype(float)
        pad = lambda m: np.pad(m, ((1, 1), (1, 1)) + ((0, 0),) * (m.ndim - 2), mode="edge")
        L = pad(lab[..., 0] * a); A = pad(a)
        s = sum(L[1+dy:h+1+dy, 1+dx:w+1+dx] for dy in (-1, 0, 1) for dx in (-1, 0, 1)); n = sum(A[1+dy:h+1+dy, 1+dx:w+1+dx] for dy in (-1, 0, 1) for dx in (-1, 0, 1))
        lab[..., 0] += sharpen * (lab[..., 0] - s / np.maximum(n, 1))
    lab[..., 0] = (lab[..., 0] - 0.45) * contrast + 0.45; lab[..., 1:] *= sat
    if dither > 0:
        t = np.tile(BAYER, (h // 4 + 1, w // 4 + 1))[:h, :w]; lab[..., 0] += t * dither
    flat = lab.reshape(-1, 3); out = np.zeros(h * w, np.uint8)
    em = np.zeros(h * w, bool) if emit is None else (emit.reshape(-1) > 110)
    for mask, idxs in ((~em, normal), (em, bright)):
        sel = np.nonzero(mask)[0]
        if not len(sel): continue
        q = P.PAL_LAB[idxs]
        for i in range(0, len(sel), 20000):
            s = sel[i:i+20000]; d = flat[s][:, None, :] - q[None]; dd = d[..., 0]**2 * 1.0 + d[..., 1]**2 * 2.2 + d[..., 2]**2 * 2.2
            out[s] = idxs[np.argmin(dd, 1)]
    return out.reshape(h, w)

def despeckle(idx):
    """saca pixeles sueltos del contorno"""
    a = idx > 0; p = np.pad(a, 1).astype(int); n = p[:-2, 1:-1] + p[2:, 1:-1] + p[1:-1, :-2] + p[1:-1, 2:]
    idx = idx.copy(); idx[a & (n == 0)] = 0
    return idx

def load(base):
    meta = json.load(open(base + ".json")); raw = np.fromfile(base + ".raw", np.uint8); shots = []
    for s in meta["shots"]:
        n = s["w"] * s["h"] * 5; shots.append((s, raw[s["off"]:s["off"]+n].reshape(s["h"], s["w"], 5)))
    return meta, shots

def process(base, **kw):
    meta, shots = load(base); out = []
    for s, px in shots:
        a = px[..., 3] / 255.0; idx = quantize(px[..., :3], px[..., 4], alpha=a, **kw); idx[a < 0.5] = 0; idx = despeckle(idx)
        ys, xs = np.nonzero(idx)
        if len(ys) == 0: y0 = x0 = 0; y1 = x1 = 1
        else: y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
        out.append(dict(frame=s["frame"], rot=s["rot"], rots=s["rots"], idx=idx[y0:y1, x0:x1], ax=s["ax"] - x0, ay=s["ay"] - y0,
                        weak=[dict(id=w["id"], x=w["x"], y=w["y"], r=w["r"], vis=w["vis"]) for w in s["weak"]]))
    return meta, out

def save(base, meta, out):
    arrs = {"i%d" % i: o["idx"] for i, o in enumerate(out)}
    info = [dict((k, v) for k, v in o.items() if k != "idx") for o in out]
    np.savez_compressed(base + ".idx.npz", meta=json.dumps(dict(name=meta["name"], ppu=meta["ppu"], shots=info)), **arrs)

def sheet(out, path, scale=3, bg="oscuro", weak=True, cols=None):
    """hoja de contacto: una fila por cuadro, una columna por rotacion"""
    frames = []; [frames.append(o["frame"]) for o in out if o["frame"] not in frames]
    singles = [f for f in frames if max(o["rots"] for o in out if o["frame"] == f) == 1]; multi = [f for f in frames if f not in singles]
    ax = max(o["ax"] for o in out); rx = max(o["idx"].shape[1] - o["ax"] for o in out); ay = max(o["ay"] for o in out); by = max(o["idx"].shape[0] - o["ay"] for o in out)
    cw, ch = int(ax + rx) + 6, int(ay + by) + 6; rows = [[o for o in out if o["frame"] == f] for f in multi]; n = max([len(r) for r in rows] or [cols or 6]); n = max(n, 1)
    sing = [o for o in out if o["frame"] in singles]; rows += [sing[i:i+n] for i in range(0, len(sing), n)]
    base = (70, 74, 92) if bg == "claro" else (26, 24, 40); W, H = n * cw, len(rows) * ch; img = np.zeros((H, W, 3), np.uint8); img[:] = base; marks = []
    for j, r in enumerate(rows):
        for i, o in enumerate(r):
            x = int(i * cw + 3 + ax - o["ax"]); y = int(j * ch + 3 + ay - o["ay"]); h, w = o["idx"].shape; reg = img[y:y+h, x:x+w]; m = o["idx"][:reg.shape[0], :reg.shape[1]] > 0; reg[m] = P.PAL[o["idx"][:reg.shape[0], :reg.shape[1]]][m]
            marks.append((i * cw + 3, j * ch + 2, "%s r%d" % (o["frame"], o["rot"]), [(i * cw + 3 + ax + q["x"], j * ch + 3 + ay - q["y"], q["r"], q["vis"]) for q in o["weak"]]))
    im = Image.fromarray(img).resize((W * scale, H * scale), Image.NEAREST); d = ImageDraw.Draw(im)
    for x, y, t, ws in marks:
        d.text((x * scale, y * scale), t, fill=(200, 200, 220))
        if weak:
            for wx, wy, r, v in ws: d.ellipse([(wx - r) * scale, (wy - r) * scale, (wx + r) * scale, (wy + r) * scale], outline=(80, 255, 220) if v else (120, 60, 90))
    im.save(path); return im.size

if __name__ == "__main__":
    ap = argparse.ArgumentParser(); ap.add_argument("base"); ap.add_argument("--sheet"); ap.add_argument("--scale", type=int, default=3); ap.add_argument("--bg", default="oscuro"); ap.add_argument("--noweak", action="store_true")
    ap.add_argument("--dither", type=float, default=0.035); ap.add_argument("--sharpen", type=float, default=0.35); ap.add_argument("--contrast", type=float, default=1.08); ap.add_argument("--sat", type=float, default=1.12)
    a = ap.parse_args(); meta, out = process(a.base, dither=a.dither, sharpen=a.sharpen, contrast=a.contrast, sat=a.sat); save(a.base, meta, out)
    tot = sum(o["idx"].size for o in out); print("%d cuadros, %d pixeles, mayor %dx%d" % (len(out), tot, max(o["idx"].shape[1] for o in out), max(o["idx"].shape[0] for o in out)))
    if a.sheet: print("hoja", a.sheet, sheet(out, a.sheet, a.scale, a.bg, not a.noweak))
