"""Armado del arte de ZAFRA.

  python3 tools/arte.py modelo peon [--frames a0,a1] [--rots 0,2] [--ss 3] [--threads 2] [--scale 3] [--bg claro]
      Compila tools/sculpt/models/peon.cpp, fotografia, cuantiza y deja la hoja en build/hojas/peon.png
      (con --frames o --rots es un vistazo rapido en build/vista/, no pisa la version completa)
  python3 tools/arte.py textura ladrillo [--ss 3]
      Compila tools/sculpt/tex/ladrillo.cpp (modo textura). Cada cuadro es una textura con ese nombre.
      Vista previa repetida 3x2 en build/hojas/tex_NOMBRE.png y datos en build/tex/NOMBRE.npz
  python3 tools/arte.py imagen titulo [--ss 2]
      Compila tools/sculpt/pics/titulo.cpp (camara en perspectiva) y deja build/pics/NOMBRE.npz y .png
  python3 tools/arte.py todo            arma todo lo que falta o cambio
  python3 tools/arte.py empaquetar      junta todo en src/assets/

Ajustes de cuantizado por archivo: en las primeras lineas del .cpp,  // q: dither=0.03 contrast=1.1 sat=1.1 sharpen=0.3
"""
import sys, os, re, subprocess, argparse, json, glob, time
from concurrent.futures import ThreadPoolExecutor
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE); sys.path.insert(0, HERE)
import palette as P, sprites as S
B = os.path.join(ROOT, "build"); SC = os.path.join(HERE, "sculpt")
for d in ("raw", "vista", "hojas", "tex", "pics", "bin"): os.makedirs(os.path.join(B, d), exist_ok=True)

def newer(dst, *srcs): return os.path.exists(dst) and all(os.path.getmtime(dst) >= os.path.getmtime(s) for s in srcs if os.path.exists(s))
def compile_(kind, name):
    src = os.path.join(SC, kind, name + ".cpp"); out = os.path.join(B, "bin", kind + "_" + name)
    if not newer(out, src, os.path.join(SC, "sculpt.hpp"), os.path.join(SC, "rig.hpp"), *glob.glob(os.path.join(SC, kind, "*.hpp"))):
        subprocess.run(["g++", "-O3", "-march=native", "-ffast-math", "-std=c++17", "-pthread", "-o", out, src], check=True)
    return src, out
def params(src):
    m = re.search(r"//\s*q:\s*(.+)", "".join(open(src, encoding="utf-8").readlines()[:12])); return {k: float(v) for k, v in re.findall(r"(\w+)=([\d.\-]+)", m.group(1))} if m else {}
def run(exe, outdir, a, extra=()):
    cmd = [exe, "--out", outdir, "--ss", str(a.ss), "--threads", str(a.threads), *extra]
    if a.frames: cmd += ["--frames", a.frames]
    if a.rots: cmd += ["--rots", a.rots]
    subprocess.run(cmd, check=True)
def base_of(outdir, exe_name, before):
    c = [f for f in glob.glob(os.path.join(outdir, "*.json")) if os.path.getmtime(f) >= before - 0.01]; return max(c, key=os.path.getmtime)[:-5]

def modelo(name, a):
    src, exe = compile_("models", name); part = bool(a.frames or a.rots); od = os.path.join(B, "vista" if part else "raw"); t = time.time(); run(exe, od, a); base = base_of(od, name, t)
    meta, out = S.process(base, **params(src)); S.save(base, meta, out); hoja = os.path.join(B, "hojas" if not part else "vista", meta["name"] + ".png"); sz = S.sheet(out, hoja, a.scale, a.bg, not a.noweak)
    if not part and os.path.exists(base + ".raw"): os.remove(base + ".raw")
    print("%s: %d cuadros, %d px, mayor %dx%d, hoja %s %s, %.1fs" % (meta["name"], len(out), sum(o["idx"].size for o in out), max(o["idx"].shape[1] for o in out), max(o["idx"].shape[0] for o in out), hoja, sz, time.time() - t))

def save_tex(name, idx, mask=False, **meta):
    """idx: HxW uint8 de indices, lados multiplos de 128"""
    h, w = idx.shape; assert h % 128 == 0 and w % 128 == 0, (name, idx.shape); np.savez_compressed(os.path.join(B, "tex", name + ".npz"), idx=idx, meta=json.dumps(dict(name=name, mask=bool(mask), **meta)))
    n = (2, 3) if max(h, w) <= 128 else (1, 2); im = P.PAL[np.tile(idx, n)].copy(); im[np.tile(idx, n) == 0] = (150, 40, 150); Image.fromarray(im).resize((im.shape[1] * 3, im.shape[0] * 3), 0).save(os.path.join(B, "hojas", "tex_" + name + ".png"))
def textura(name, a):
    src, exe = compile_("tex", name); od = os.path.join(B, "vista"); t = time.time(); run(exe, od, a); base = base_of(od, name, t); meta, shots = S.load(base)
    for s, px in shots:
        al = px[..., 3] / 255.0; idx = S.quantize(px[..., :3], px[..., 4], alpha=al, **params(src)); idx[al < 0.5] = 0; save_tex(s["frame"], idx, mask=bool((idx == 0).any())); print("textura", s["frame"], idx.shape[::-1], "con huecos" if (idx == 0).any() else "")
def save_pic(name, idx, scale=2):
    np.savez_compressed(os.path.join(B, "pics", name + ".npz"), idx=idx); im = P.PAL[idx]; Image.fromarray(im).resize((im.shape[1] * scale, im.shape[0] * scale), 0).save(os.path.join(B, "hojas", "pic_" + name + ".png"))
def imagen(name, a):
    src, exe = compile_("pics", name); od = os.path.join(B, "vista"); t = time.time(); run(exe, od, a); base = base_of(od, name, t); meta, shots = S.load(base)
    for s, px in shots: idx = S.quantize(px[..., :3], px[..., 4], **params(src)); idx[(px[..., 3] < 128) | (idx == 0)] = 1 if px[..., 3].min() > 0 else 0; save_pic(s["frame"], idx); print("imagen", s["frame"], idx.shape[::-1])

def save_sprite2d(name, frames, ppu=2, hoja=True, **q):
    """Sprites dibujados en 2D con numpy/PIL (efectos, carteles). frames: lista de dicts
    {frame, rgb: HxWx3 uint8, alpha: HxW 0..1, emit: HxW 0..255 o None, ax, ay, weak: []}
    ax, ay = pixel del origen (en x, el centro; en y, el piso, el techo o el centro segun el objeto)."""
    out = []
    for f in frames:
        al = f["alpha"]; idx = S.quantize(f["rgb"], f.get("emit"), alpha=al, **q); idx[al < 0.5] = 0; ys, xs = np.nonzero(idx); y0, y1, x0, x1 = (ys.min(), ys.max() + 1, xs.min(), xs.max() + 1) if len(ys) else (0, 1, 0, 1)
        out.append(dict(frame=f["frame"], rot=0, rots=1, idx=idx[y0:y1, x0:x1], ax=float(f["ax"] - x0), ay=float(f["ay"] - y0), weak=f.get("weak", [])))
    meta = dict(name=name, ppu=ppu); S.save(os.path.join(B, "raw", name), meta, out)
    if hoja: print(name, len(out), "cuadros", S.sheet(out, os.path.join(B, "hojas", name + ".png"), 3, cols=8))

if __name__ == "__main__":
    ap = argparse.ArgumentParser(); ap.add_argument("que"); ap.add_argument("nombre", nargs="?"); ap.add_argument("--frames"); ap.add_argument("--rots"); ap.add_argument("--ss", type=int, default=3); ap.add_argument("--threads", type=int, default=2); ap.add_argument("--scale", type=int, default=2); ap.add_argument("--bg", default="oscuro"); ap.add_argument("--noweak", action="store_true"); a = ap.parse_args()
    if a.que == "modelo": modelo(a.nombre, a)
    elif a.que == "textura": textura(a.nombre, a)
    elif a.que == "imagen": imagen(a.nombre, a)
    elif a.que == "todo":
        jobs = [(k, os.path.basename(f)[:-4]) for k, d in (("modelo", "models"), ("textura", "tex"), ("imagen", "pics")) for f in sorted(glob.glob(os.path.join(SC, d, "*.cpp")))]
        with ThreadPoolExecutor(2) as ex: list(ex.map(lambda j: subprocess.run([sys.executable, __file__, j[0], j[1], "--threads", "2"], check=True), jobs))
        for f in sorted(glob.glob(os.path.join(HERE, "tex", "*.py"))): subprocess.run([sys.executable, f], check=True)
    elif a.que == "empaquetar":
        import empaquetar; empaquetar.main()
