// carga los modulos del juego en Node, sin navegador
import fs from 'node:fs'; import vm from 'node:vm'; import path from 'node:path'; import { fileURLToPath } from 'node:url';
export const RAIZ = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..');
export function cargar(mods, exporta, niveles = false) {
  const dir = path.join(RAIZ, 'src/js'); const fs1 = fs.readdirSync(dir).filter(f => f.endsWith('.js')).sort(); let src = '';
  for (const f of fs1) if (mods === '*' || mods.some(m => f.startsWith(m))) src += `\n//# ${f}\n` + fs.readFileSync(path.join(dir, f), 'utf8');
  if (niveles) for (const f of fs.readdirSync(path.join(RAIZ, 'src/levels')).filter(f => f.endsWith('.js')).sort()) src += '\n' + fs.readFileSync(path.join(RAIZ, 'src/levels', f), 'utf8');
  const ctx = { console, atob, Response, Blob, DecompressionStream, performance, setTimeout, clearTimeout, URLSearchParams, NODE: true }; ctx.globalThis = ctx; vm.createContext(ctx);
  vm.runInContext('"use strict";' + src + `\n;globalThis.__x = { ${exporta.join(',')} };`, ctx, { filename: 'zafra.js' }); return ctx.__x;
}
