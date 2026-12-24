// carga los modulos del juego en Node, sin navegador
import fs from 'node:fs'; import vm from 'node:vm'; import path from 'node:path'; import { fileURLToPath } from 'node:url';
export const RAIZ = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..');
// niveles: false | true (todos) | ['l1', ...]
export function cargar(mods, exporta, niveles = false) {
  const dir = path.join(RAIZ, 'src/js'); const fs1 = fs.readdirSync(dir).filter(f => f.endsWith('.js')).sort(); let src = '';
  for (const f of fs1) if (mods === '*' || mods.some(m => f.startsWith(m))) src += `\n//# ${f}\n` + fs.readFileSync(path.join(dir, f), 'utf8');
  if (niveles === true) for (const f of fs.readdirSync(path.join(RAIZ, 'src/levels')).filter(f => f.endsWith('.js')).sort()) src += '\n(() => {\n' + fs.readFileSync(path.join(RAIZ, 'src/levels', f), 'utf8') + '\n})();';
  else if (niveles) for (const n of niveles) for (const d of ['src/levels', 'src/levels/prueba']) { const f = path.join(RAIZ, d, n + '.js'); if (fs.existsSync(f)) { src += '\n(() => {\n' + fs.readFileSync(f, 'utf8') + '\n})();'; break; } }
  const ctx = { console, atob, Response, Blob, DecompressionStream, performance, setTimeout, clearTimeout, URLSearchParams, NODE: true }; ctx.globalThis = ctx; vm.createContext(ctx);
  vm.runInContext('"use strict";' + src + `\n;globalThis.__x = { ${exporta.join(',')} };`, ctx, { filename: 'zafra.js' }); return ctx.__x;
}

// carga el arte empaquetado (siluetas y puntos flojos) para que los tiros se decidan como en el telefono. Devuelve false si todavia no hay arte
export async function arteReal(X) {
  const zlib = await import('node:zlib'), d = path.join(RAIZ, 'src/assets'); if (!fs.existsSync(path.join(d, 'meta.json'))) return false; const crudo = new Set(['palette', 'colormap']);
  const abre = b => { try { return zlib.inflateRawSync(b); } catch { return zlib.inflateSync(b); } };
  await X.Arte.cargar(JSON.parse(fs.readFileSync(path.join(d, 'meta.json'), 'utf8')), async n => { const b = fs.readFileSync(path.join(d, n + '.bin')); return new Uint8Array(crudo.has(n) ? b : abre(b)); }); return true; }
