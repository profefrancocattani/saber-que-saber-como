// arma el HTML unico. node tools/build.mjs [salida] [--prueba]
import fs from 'node:fs'; import path from 'node:path'; import { fileURLToPath } from 'node:url';
const R = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..'), arg = process.argv.slice(2), prueba = arg.includes('--prueba'), sal = arg.find(a => !a.startsWith('--')) || (prueba ? 'build/prueba.html' : 'index.html');
const js = d => fs.existsSync(path.join(R, d)) ? fs.readdirSync(path.join(R, d)).filter(f => f.endsWith('.js')).sort().map(f => [d + '/' + f, fs.readFileSync(path.join(R, d, f), 'utf8')]) : [];
const partes = [...js('src/js').filter(([f]) => !f.includes('/90-')), ...js('src/levels'), ...(prueba ? js('src/levels/prueba') : []), ...js('src/js').filter(([f]) => f.includes('/90-'))];
const codigo = partes.map(([f, s]) => `// ===== ${f} =====\n${s}`).join('\n').replace(/<\/script/gi, '<\\/script'); const b64 = f => fs.readFileSync(path.join(R, 'src/assets', f)).toString('base64');
const bloques = ['palette', 'colormap', 'lut', 'spr', 'tex', 'pics'].map(n => `<script type="text/plain" id="A_${n}">${b64(n + '.bin')}</script>`).join('\n') + `\n<script type="application/json" id="A_meta">${fs.readFileSync(path.join(R, 'src/assets/meta.json'), 'utf8')}</script>`;
const letra = f => fs.existsSync(path.join(R, 'src/fonts', f)) ? fs.readFileSync(path.join(R, 'src/fonts', f)).toString('base64') : '';
let t = fs.readFileSync(path.join(R, 'src/template.html'), 'utf8'); t = t.replace(/__LETRA:([\w.\-]+)__/g, (_, f) => letra(f)).replace('<!--ARTE-->', () => bloques).replace('/*CODIGO*/', () => codigo);
fs.mkdirSync(path.dirname(path.join(R, sal)), { recursive: true }); fs.writeFileSync(path.join(R, sal), t); console.log(sal, (Buffer.byteLength(t) / 1e6).toFixed(2) + ' MB', partes.length + ' modulos');
