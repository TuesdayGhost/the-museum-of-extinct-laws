(function () {
'use strict';
const { t, $, $$, clean } = MU; let cur;
let lang = 'en'; try { lang = localStorage.getItem('lang') || (navigator.language.startsWith('ja') ? 'ja' : 'en'); } catch (e) { if (navigator.language.startsWith('ja')) lang = 'ja'; }
window.LANG = () => lang;
window.tip = (e, html) => { const el = $('#tip'); if (!e) { el.hidden = true; return; } el.hidden = false; el.innerHTML = html; const w = el.offsetWidth; el.style.left = Math.min(innerWidth - w - 8, e.clientX + 14) + 'px'; el.style.top = Math.max(8, e.clientY - 44) + 'px'; };
const setLang = l => { lang = l; document.documentElement.dataset.lang = document.documentElement.lang = l; $('#lang').textContent = l === 'en' ? '日本語' : 'English'; $('#lang').lang = l === 'en' ? 'ja' : 'en'; try { localStorage.setItem('lang', l); } catch (e) { } if (cur && ROOMS[cur].relang) ROOMS[cur].relang(); };
$('#lang').onclick = () => setLang(lang === 'en' ? 'ja' : 'en');
$('#plan').innerHTML = Object.entries(ROOMS).map(([k, r]) => `<a href="#${k}" data-k="${k}" style="--c:${r.wall};--o:${r.on}" aria-label="${r.en} / ${r.ja}" title="${r.en} / ${r.ja}"><span lang="ja">${r.k}</span></a>`).join('');
function go() {
  let k = location.hash.slice(1); if (!ROOMS[k]) k = 'hall'; if (k === cur) return; clean(); tip(); if (cur) delete ROOMS[cur].relang; cur = k; const r = ROOMS[k];
  document.body.style.setProperty('--wall', r.wall); document.body.style.setProperty('--on', r.on);
  const inner = r.html(); $('#room').innerHTML = (k === 'hall' ? inner : `<div class="wall">${inner}</div>`) + `<nav class="floor" aria-label="Doors / 出口">${r.doors.map(d => `<a class="door" href="#${d}" style="--c:${ROOMS[d].wall};--o:${ROOMS[d].on}"><span class="arch" lang="ja" aria-hidden="true">${ROOMS[d].k}</span><span class="l">${t(ROOMS[d].en, ROOMS[d].ja)}</span></a>`).join('')}</nav>`;
  if (r.sign) $$('.sign').forEach(s => s.style.background = r.sign);
  $$('#plan a').forEach(a => a.dataset.k === k ? a.setAttribute('aria-current', 'page') : a.removeAttribute('aria-current')); $('#here').innerHTML = t(r.en, r.ja);
  scrollTo(0, 0); r.init(); }
setLang(lang); addEventListener('hashchange', () => { go(); $('#room').focus({ preventScroll: true }); }); go();
})();
