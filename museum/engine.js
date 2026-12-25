/* Physics of the museum. The same laws as engine/laws.hpp, re-implemented for the browser.
   tests/museum_engine_test.js checks this file against the C++ results. */
(function (g) {
'use strict';
const M = {};
M.rng = function (seed) { // mulberry32
  let a = seed >>> 0;
  return function () { a = a + 0x6D2B79F5 | 0; let t = Math.imul(a ^ a >>> 15, 1 | a); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; };
};
M.newSeed = () => (Math.random() * 4294967296) >>> 0;
M.create = function (n, rnd, p) { const x = new Uint8Array(n); p = p === undefined ? .5 : p; for (let i = 0; i < n; i++) x[i] = rnd() < p ? 1 : 0; return x; };
M.step = function (x, law) { const n = x.length, y = new Uint8Array(n); for (let i = 0; i < n; i++) y[i] = law >> (4 * x[i ? i - 1 : n - 1] + 2 * x[i] + x[i + 1 < n ? i + 1 : 0]) & 1; return y; };
M.run = function (x, law, t) { while (t-- > 0) x = M.step(x, law); return x; };
M.history = function (x, h) { for (const [l, t] of h) x = M.run(x, l, t); return x; };
M.radius = h => h.reduce((a, e) => a + e[1], 0);
/* composite local map: output bit for each window of 2R+1 cells (cell i of the window = bit i) */
M.localTable = function (h) {
  const R = M.radius(h), W = 2 * R + 1, N = 1 << W, t = new Uint8Array(N);
  for (let w = 0; w < N; w++) { let v = w, L = W; for (const [l, s] of h) for (let k = 0; k < s; k++) { let o = 0; for (let i = 0; i + 2 < L; i++) o |= (l >> (4 * (v >> i & 1) + 2 * (v >> i + 1 & 1) + (v >> i + 2 & 1)) & 1) << i; v = o; L -= 2; } t[w] = v & 1; }
  return t;
};
/* exact distribution of m-cell words after history h; creation = independent coins with P(1)=p */
M.wordDist = function (h, m, p) {
  p = p === undefined ? .5 : p; const R = M.radius(h), W = m + 2 * R, out = new Float64Array(1 << m), pow = new Float64Array(W + 1);
  for (let k = 0; k <= W; k++) pow[k] = Math.pow(p, k) * Math.pow(1 - p, W - k);
  for (let w = 0; w < 1 << W; w++) { let v = w, L = W, c = 0; for (let u = w; u; u &= u - 1) c++; for (const [l, s] of h) for (let k = 0; k < s; k++) { let o = 0; for (let i = 0; i + 2 < L; i++) o |= (l >> (4 * (v >> i & 1) + 2 * (v >> i + 1 & 1) + (v >> i + 2 & 1)) & 1) << i; v = o; L -= 2; } out[v] += pow[c]; }
  return out;
};
M.tv = function (a, b) { let s = 0; for (let i = 0; i < a.length; i++) s += Math.abs(a[i] - b[i]); return s / 2; };
M.count = function (x, m) { const n = x.length, o = new Float64Array(1 << m); for (let i = 0; i < n; i++) { let w = 0; for (let j = 0; j < m; j++) w |= x[(i + j) % n] << j; o[w] += 1 / n; } return o; };
/* exact log2 probability of a partly revealed row under a history. y[i] = 0,1 or 2 (unseen).
   This is the ideal historian: a weighted count of ancestors. -Infinity = no ancestor exists. */
M.logLik = function (table, R, y) {
  const S = 1 << 2 * R; let a = new Float64Array(S).fill(1 / S), b = new Float64Array(S), L = 0;
  for (let i = 0; i < y.length; i++) { b.fill(0); let z = 0; const o = y[i];
    for (let s = 0; s < S; s++) { const p = a[s] * .5; if (p === 0) continue; for (let q = 0; q < 2; q++) { const w = s | q << 2 * R; if (o === 2 || table[w] === o) { b[w >> 1] += p; z += p; } } }
    if (z <= 0) return -Infinity; L += Math.log2(z); const t = a; a = b; b = t; for (let s = 0; s < S; s++) a[s] /= z; }
  return L;
};
M.reverse = law => { let o = 0; for (let i = 0; i < 8; i++) if (law >> i & 1) o |= 1 << 7 - i; return o; };
/* ---- two-dimensional wing: outer-totalistic laws on a 128 x 128 torus ---- */
M.unpack = function (s) { const b = atob(s), o = new Uint8Array(b.length * 8); for (let i = 0; i < b.length; i++) { const c = b.charCodeAt(i); for (let k = 0; k < 8; k++) o[i * 8 + k] = c >> k & 1; } return o; };
M.step2 = function (x, B, S, n) {
  const y = new Uint8Array(n * n);
  for (let r = 0; r < n; r++) { const u = (r ? r - 1 : n - 1) * n, m = r * n, d = (r + 1 < n ? r + 1 : 0) * n;
    for (let c = 0; c < n; c++) { const l = c ? c - 1 : n - 1, e = c + 1 < n ? c + 1 : 0; const k = x[u + l] + x[u + c] + x[u + e] + x[m + l] + x[m + e] + x[d + l] + x[d + c] + x[d + e]; y[m + c] = (x[m + c] ? S : B) >> k & 1; } }
  return y;
};
M.bs = r => { let s = 'B'; for (let i = 0; i < 9; i++) if (r[0] >> i & 1) s += i; s += '/S'; for (let i = 0; i < 9; i++) if (r[1] >> i & 1) s += i; return s; };

/* ---- ink rubbing (takuhon). Cell data are exact; mottling, bleed and fibre are decoration. ---- */
const NT = 256, noise = new Float32Array(NT * NT);
(function () { const r = M.rng(7); const lay = (f, a) => { const q = new Float32Array(f * f); for (let i = 0; i < q.length; i++) q[i] = r(); for (let y = 0; y < NT; y++) for (let x = 0; x < NT; x++) { const u = x / NT * f, v = y / NT * f, i = u | 0, j = v | 0, s = (u - i) * (u - i) * (3 - 2 * (u - i)), t = (v - j) * (v - j) * (3 - 2 * (v - j)), k = (i + 1) % f, l = (j + 1) % f; noise[y * NT + x] += a * ((q[j * f + i] * (1 - s) + q[j * f + k] * s) * (1 - t) + (q[l * f + i] * (1 - s) + q[l * f + k] * s) * t); } }; lay(5, .5); lay(16, .3); lay(64, .2); })();
const hash = (x, y) => { let h = Math.imul(x, 374761393) + Math.imul(y, 668265263) | 0; h = Math.imul(h ^ h >>> 13, 1274126177); return ((h ^ h >>> 16) >>> 0) / 4294967296; };
M.INK = [24, 27, 36]; M.PAPER = [236, 235, 227];
/* cells: Uint8Array w*h; s: pixels per cell; opt.seen: Uint8Array mask (0 = paper not yet rubbed) */
M.rub = function (cv, cells, w, h, s, opt) {
  opt = opt || {}; const ink = opt.ink || M.INK, pap = opt.paper || M.PAPER, seen = opt.seen, sx = opt.seed || 0, W = w * s, H = h * s;
  if (cv.width !== W || cv.height !== H) { cv.width = W; cv.height = H; }
  const c = cv.getContext('2d'), im = c.createImageData(W, H), d = im.data; let k = 0;
  for (let y = 0; y < H; y++) for (let x = 0; x < W; x++, k += 4) {
    const h1 = hash(x + sx, y), h2 = hash(y + 991, x + sx), jx = s > 2 ? (h1 - .5) * .9 : 0, jy = s > 2 ? (h2 - .5) * .9 : 0;
    let cx = (x + jx) / s | 0, cy = (y + jy) / s | 0; if (cx < 0) cx = 0; if (cy < 0) cy = 0; if (cx >= w) cx = w - 1; if (cy >= h) cy = h - 1;
    const i = cy * w + cx, nz = noise[(y * 1 + sx & NT - 1) * NT + (x * 1 + sx * 3 & NT - 1)]; let a;
    if (seen && !seen[i]) a = .015 + .03 * h1; else if (cells[i]) { a = 1.06 - .52 * Math.max(0, nz - .42) * 2 - (h1 > .93 ? .4 * h2 : 0) - .08 * h1; } else a = .05 + .07 * nz + (h1 > .985 ? .22 : 0);
    a = a < 0 ? 0 : a > 1 ? 1 : a; const f = (h2 - .5) * 7;
    d[k] = pap[0] + (ink[0] - pap[0]) * a + f; d[k + 1] = pap[1] + (ink[1] - pap[1]) * a + f; d[k + 2] = pap[2] + (ink[2] - pap[2]) * a + f; d[k + 3] = 255;
  }
  c.putImageData(im, 0, 0);
};
/* the dictionary (docs/THEOREMS.md T7): a beginning for law 76 -> the beginning for law 28 with the same present */
M.translate = function (x) { const n = x.length, y = M.step(x, 76), p = [], z = new Uint8Array(n); for (let i = 0; i < n; i++) if (y[i]) p.push(i); if (!p.length || x.every(v => v)) return null;
  p.forEach((i, k) => { let j = p[(k + 1) % p.length]; const nextStarts = !x[(j + n - 1) % n]; if (j <= i) j += n; if (!x[(i + n - 1) % n]) for (let q = i; q < j - (nextStarts ? 1 : 0); q++) z[q % n] = 1; }); return z; };

/* strata: rows of a world, newest on top; colour = pigment of the reigning law */
M.PIG = { gunjo: [38, 70, 132], rokusho: [54, 122, 98], bengara: [152, 58, 42], odo: [190, 134, 44], fuji: [108, 92, 150], asagi: [30, 128, 142], sumi: [40, 42, 52], enji: [136, 36, 72] };
M.strata = function (cv, rows, s) { // rows: [{x:Uint8Array,c:[r,g,b]}], index 0 = top
  const w = rows[0].x.length, h = rows.length; if (cv.width !== w * s || cv.height !== h * s) { cv.width = w * s; cv.height = h * s; }
  const c = cv.getContext('2d'), im = c.createImageData(w * s, h * s), d = im.data; let k = 0;
  for (let y = 0; y < h * s; y++) { const r = rows[y / s | 0], x = r.x, q = r.c; for (let X = 0; X < w * s; X++, k += 4) { const on = x[X / s | 0], n = noise[(y & 255) * 256 + (X & 255)], f = (hash(X, y) - .5) * 9; const b = on ? .88 + .24 * n : 0; for (let j = 0; j < 3; j++) d[k + j] = on ? q[j] * b + f : M.PAPER[j] * .97 + q[j] * .03 + f; d[k + 3] = 255; } }
  c.putImageData(im, 0, 0);
};
g.Museum = M; if (typeof module !== 'undefined') module.exports = M;
})(typeof window !== 'undefined' ? window : globalThis);
