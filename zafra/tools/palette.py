"""Paleta de ZAFRA: 16 rampas de 16 colores. El indice 0 es transparente.
Las rampas 14 y 15 son de brillo pleno: la oscuridad no las apaga."""
import json, sys, os
import numpy as np

# cada rampa: lista de paradas (posicion 0..15, hex)
RAMPS = [
 ("hierro",   [(0,"#07070c"),(4,"#23242f"),(8,"#4b4f5c"),(12,"#868a93"),(15,"#cfd2d2")]),
 ("hueso",    [(0,"#120e18"),(4,"#443a42"),(8,"#8b7c6e"),(12,"#cfc0a0"),(15,"#fff8e2")]),
 ("bagazo",   [(0,"#140c10"),(4,"#4a3020"),(8,"#8f6630"),(12,"#cfa050"),(15,"#f5de98")]),
 ("cuero",    [(0,"#100810"),(4,"#33191a"),(8,"#643722"),(12,"#9c6338"),(15,"#d39f6a")]),
 ("ladrillo", [(0,"#150812"),(4,"#451a22"),(8,"#833a30"),(12,"#b9624a"),(15,"#e79c7c")]),
 ("oxido",    [(0,"#160709"),(4,"#4c1710"),(8,"#933410"),(12,"#cf5e18"),(15,"#f59a42")]),
 ("piel",     [(0,"#1a0a10"),(4,"#4d2520"),(8,"#8a4c36"),(12,"#c0805a"),(15,"#eebd92")]),
 ("sangre",   [(0,"#130308"),(4,"#430712"),(8,"#86101a"),(12,"#c4242a"),(15,"#f06858")]),
 ("melaza",   [(0,"#0a0407"),(4,"#28100b"),(8,"#5c280c"),(12,"#a35a10"),(15,"#e2a02c")]),
 ("bronce",   [(0,"#130c08"),(4,"#4a320c"),(8,"#8f6a14"),(12,"#d3a92c"),(15,"#ffe98a")]),
 ("verdin",   [(0,"#050f14"),(4,"#0f3a3c"),(8,"#236f66"),(12,"#56ad92"),(15,"#aaead0")]),
 ("canaveral",[(0,"#080f0e"),(4,"#1b3018"),(8,"#40601f"),(12,"#82992f"),(15,"#ccd96c")]),
 ("noche",    [(0,"#05051a"),(4,"#151a46"),(8,"#2e3f86"),(12,"#5f7cc4"),(15,"#abc6f2")]),
 ("ceniza",   [(0,"#0d0716"),(4,"#33203f"),(8,"#66476c"),(12,"#a07c9c"),(15,"#dcc0d2")]),
 ("brasa",    [(0,"#4a0a08"),(4,"#a8200a"),(8,"#f05a0c"),(11,"#ffa31e"),(13,"#ffdc5a"),(15,"#fffbdc")]),
 ("luzmala",  [(0,"#04383c"),(4,"#0a7a70"),(8,"#22c49a"),(11,"#78f0b8"),(13,"#c0ffd8"),(15,"#f6fff4")]),
]
def hx(s): return np.array([int(s[i:i+2],16) for i in (1,3,5)],float)
def srgb2lin(c): c=np.asarray(c)/255.0; return np.where(c<=0.04045,c/12.92,((c+0.055)/1.055)**2.4)
def lin2srgb(c): c=np.clip(c,0,1); return np.where(c<=0.0031308,c*12.92,1.055*c**(1/2.4)-0.055)*255
M1=np.array([[0.4122214708,0.5363325363,0.0514459929],[0.2119034982,0.6806995451,0.1073969566],[0.0883024619,0.2817188376,0.6299787005]])
M2=np.array([[0.2104542553,0.7936177850,-0.0040720468],[1.9779984951,-2.4285922050,0.4505937099],[0.0259040371,0.7827717662,-0.8086757660]])
def oklab(rgb): return np.cbrt(np.maximum(srgb2lin(rgb)@M1.T,0))@M2.T
def unoklab(lab): return lin2srgb(((lab@np.linalg.inv(M2).T)**3)@np.linalg.inv(M1).T)

def build():
    pal=np.zeros((256,3))
    for r,(name,stops) in enumerate(RAMPS):
        xs=[s[0] for s in stops]; labs=np.array([oklab(hx(s[1])) for s in stops])
        for i in range(16):
            lab=np.array([np.interp(i,xs,labs[:,k]) for k in range(3)])
            pal[r*16+i]=np.clip(unoklab(lab),0,255)
    pal=np.round(pal).astype(np.uint8)
    return pal
PAL=build(); PAL_LAB=oklab(PAL.astype(float))
NORMAL=np.arange(1,224); BRIGHT=np.arange(224,256)

def colormap(levels=32):
    """fila 0 = plena luz, fila levels-1 = casi noche. Oscurece hacia el indigo."""
    night=srgb2lin(np.array([10,9,30.0])); lin=srgb2lin(PAL.astype(float)); out=np.zeros((levels,256),np.uint8)
    for l in range(levels):
        t=l/(levels-1); k=(1-t)**1.55*0.985+0.015
        col=lin*k+night*(1-k)*0.55*np.clip(lin.max(1,keepdims=True)*3,0.25,1)
        lab=oklab(lin2srgb(col))
        for i in range(1,256):
            if i>=224:
                # brillo pleno: solo baja un poco en la oscuridad total
                r=i&15; base=i&0xF0; out[l,i]=base+max(0,int(round(r-2.0*t*t)))
                continue
            w=PAL_LAB[NORMAL]-lab[i]; d=(w[:,0]*1.0)**2+(w[:,1]*1.6)**2+(w[:,2]*1.6)**2
            out[l,i]=NORMAL[int(np.argmin(d))]
        if l==0: out[l]=np.arange(256)
    out[:,0]=0
    return out

if __name__=="__main__":
    from PIL import Image
    here=os.path.dirname(os.path.abspath(__file__)); assets=os.path.join(here,"..","src","assets"); os.makedirs(assets,exist_ok=True)
    open(os.path.join(assets,"palette.bin"),"wb").write(PAL.tobytes())
    cm=colormap(); open(os.path.join(assets,"colormap.bin"),"wb").write(cm.tobytes())
    out=sys.argv[1] if len(sys.argv)>1 else None
    if out:
        im=PAL.reshape(16,16,3).repeat(24,0).repeat(24,1); cmi=PAL[cm].repeat(8,0).repeat(4,1)
        W=max(im.shape[1],cmi.shape[1]); H=im.shape[0]+cmi.shape[0]+8; c=np.zeros((H,W,3),np.uint8); c[:im.shape[0],:im.shape[1]]=im; c[im.shape[0]+8:,:cmi.shape[1]]=cmi
        Image.fromarray(c).save(out)
