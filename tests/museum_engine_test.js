// Checks the browser engine against the C++ results: 2-D specimens bit for bit, exact fossils, phantoms, theorems.
global.window = globalThis; const M = require('../museum/engine.js'); require('../museum/data.js'); const D = window.MUSEUM_DATA; let bad = 0; const ok = (n, c) => { if (!c) bad++; console.log((c ? 'ok   ' : 'FAIL ') + n); };
for (const s of D.specimens.slice(0, 6)) { let x = M.unpack(s.ext); for (let i = 0; i < 1000; i++) x = M.step2(x, s.B[0], s.B[1], 128); const e = M.unpack(s.end); ok('specimen ' + s.id + ' after 1000 steps equals C++ bit for bit', x.every((v, i) => v === e[i])); }
const mu = M.wordDist([], 5); let z = []; for (let l = 0; l < 256; l++) if (M.tv(M.wordDist([[l, 1]], 5), mu) < 1e-12) z.push(l); ok('30 traceless laws', JSON.stringify(z) === JSON.stringify(D.gentle));
for (const e of D.phantomEx) ok('phantom ' + e.slice(0, 5), M.tv(M.wordDist([[e[0], 1], [e[1], 1], [e[2], 1]], 9), M.wordDist([[e[3], e[4]], [e[2], 1]], 9)) < 1e-12);
const r = M.rng(5); let x = M.create(4096, r), y = M.run(x, 180, 32), m = 0; for (let i = 0; i < 4096; i++) m += y[i] !== x[(i - 32 + 4096) % 4096]; ok('law 180 returns at t=32, mismatches ' + m, m === 0);
ok('twins 28,56,70,98,50,76', [28, 56, 70, 98, 76].every(l => M.tv(M.wordDist([[l, 1]], 9), M.wordDist([[50, 1]], 9)) < 1e-12));
{ let bad2 = 0, seenZ = new Set(), n2 = 0; for (let i = 1; i < 4095; i++) { const a = Uint8Array.from({ length: 12 }, (_, k) => i >> k & 1), b = M.translate(a), p = M.step(a, 76), q2 = M.step(b, 28); n2++; if (!p.every((v, k) => v === q2[k])) bad2++; seenZ.add(b.join('')); } ok(`dictionary 76 -> 28 on all ${n2} rings of 12 cells: same present, one-to-one`, !bad2 && seenZ.size === n2); }
// ideal historian: normalised likelihood over all 2^6 windows
const h = [[110, 1], [30, 1]], T = M.localTable(h); let q = 0; for (let w = 0; w < 64; w++) q += Math.pow(2, M.logLik(T, 2, [0, 1, 2, 3, 4, 5].map(i => w >> i & 1))); ok('likelihoods sum to 1: ' + q, Math.abs(q - 1) < 1e-12);
process.exit(bad ? 1 : 0);
