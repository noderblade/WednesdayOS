/* Web API host. The module owns all application and desktop state. */
'use strict';
const $ = (q) => document.querySelector(q),
  $$ = (q) => [...document.querySelectorAll(q)];
const by = (id) => document.getElementById(id);
const decoder = new TextDecoder(),
  encoder = new TextEncoder();
const root = document.documentElement;
const popup = by('popup'),
  desk = by('desk'),
  film = by('film'),
  cinema = by('cinema');
const px = (n) => n + 'px',
  unit = (n) => n + 'rem';
const clamp = (n, lo, hi) => Math.max(lo, Math.min(n, hi));
const xml = (id, body) => '<i data-icon="' + id + '">' + (body || graphic(id)) + '</i>';
const idOf = (el) => +(el.closest('[data-id]')?.dataset.id || 0);
let core,
  scale = 1,
  screenW,
  screenH,
  scene = -1,
  selected = 0,
  is24 = false,
  hideMask = 0,
  bin = 0;
let trigger = null,
  menuKind = 0,
  drag = null,
  menuPoint = null,
  sorted = false,
  moveData = {},
  chorus = false;
let lastTouch = false,
  wall = 0;
const liveData = {};
function get(key, otherwise = '') {
  if (key in liveData) return liveData[key];
  try {
    return localStorage.getItem('wed1.' + key) ?? otherwise;
  } catch {
    return otherwise;
  }
}
function save(key, value) {
  liveData[key] = String(value);
  try {
    localStorage.setItem('wed1.' + key, String(value));
    return true;
  } catch {
    return false;
  }
}
function str(ptr) {
  const bytes = new Uint8Array(core.memory.buffer);
  return decoder.decode(bytes.subarray(ptr, bytes.indexOf(0, ptr)));
}
function sendText(s) {
  const buf = new Uint8Array(core.memory.buffer, core.input(), 2048);
  buf.fill(0);
  encoder.encodeInto(s, buf.subarray(0, 2047));
}
function title(i) {
  return str(core.name(i));
}
function asset(filename) {
  if (window.bundle && bundle[filename]) {
    const s = atob(bundle[filename]),
      a = new Uint8Array(s.length);
    for (let i = 0; i < s.length; i++) a[i] = s.charCodeAt(i);
    return Promise.resolve(a.buffer);
  }
  return fetch(filename).then((r) => {
    if (!r.ok) throw Error(filename + ' ' + r.status);
    return r.arrayBuffer();
  });
}
function download(blob, name) {
  const a = document.createElement('a');
  a.download = name;
  a.href = URL.createObjectURL(blob);
  document.body.append(a);
  a.click();
  a.remove();
  setTimeout(() => URL.revokeObjectURL(a.href), 3000);
}
/* Normal playback follows the audio clock. Initial startup also runs when autoplay is blocked. */
let ctx,
  gain,
  activeSource,
  cancelToken = 0,
  audioBuffer,
  vol = 0.62;
const sourceFile = asset('wednesday.m4a').catch(() => null);
function unlock() {
  try {
    if (!ctx) {
      ctx = new (window.AudioContext || window.webkitAudioContext)();
      gain = ctx.createGain();
      gain.gain.value = vol;
      gain.connect(ctx.destination);
      audioBuffer = sourceFile
        .then((b) => ctx.decodeAudioData(b.slice(0)))
        .catch(async () => ctx.decodeAudioData(await asset('wednesday.mp3')))
        .catch(() => null);
    }
    if (ctx.state === 'suspended') ctx.resume().catch(() => {});
  } catch {}
}
function sample(count, ptr) {
  if (!ctx || vol === 0) return;
  const wave = ctx.createBuffer(1, count, 48000);
  const input = new Int16Array(core.memory.buffer, ptr, count),
    out = wave.getChannelData(0);
  for (let i = 0; i < count; i++) out[i] = input[i] / 32768;
  const s = ctx.createBufferSource();
  s.buffer = wave;
  s.connect(gain);
  s.start();
}
function stopAudio() {
  cancelToken++;
  if (activeSource) {
    try {
      activeSource.stop();
    } catch {}
    activeSource.disconnect();
    activeSource = null;
  }
  document.body.classList.remove('listening');
}
// A suspended AudioContext can wait indefinitely for the first real gesture.
// The visual boot always starts. Audio may join it at the matching offset.
function playStartup(end) {
  stopAudio();
  const token = cancelToken,
    start = performance.now();
  let decoded;
  unlock();
  Promise.resolve(audioBuffer).then((data) => {
    decoded = data;
  });
  function tick() {
    if (token !== cancelToken) return;
    const t = Math.min(end, Math.round(performance.now() - start));
    const ready = ctx?.state === 'running';
    by('bootSound').hidden = !ctx || ready || !vol;
    if (ready && decoded && !activeSource && t < end - 30) {
      const now = ctx.currentTime;
      const fade = ctx.createGain();
      fade.gain.setValueAtTime(1, now);
      fade.gain.setValueAtTime(1, now + Math.max(0, (end - t - 100) / 1000));
      fade.gain.linearRampToValueAtTime(0, now + (end - t) / 1000);
      fade.connect(gain);
      activeSource = ctx.createBufferSource();
      activeSource.buffer = decoded;
      activeSource.connect(fade);
      activeSource.onended = () => fade.disconnect();
      activeSource.start(now, t / 1000, (end - t) / 1000);
    }
    core.frame(t);
    if (t < end && token === cancelToken) requestAnimationFrame(tick);
  }
  requestAnimationFrame(tick);
}
async function play(from, to, show) {
  stopAudio();
  const token = cancelToken;
  unlock();
  const audio = await audioBuffer;
  if (token !== cancelToken) return;
  if (ctx && ctx.state === 'suspended') await ctx.resume().catch(() => {});
  if (token !== cancelToken) return;
  const useContext = !!(ctx && audio && ctx.state === 'running');
  const now = () => (useContext ? ctx.currentTime * 1000 : performance.now());
  const start = now();
  if (useContext) {
    activeSource = ctx.createBufferSource();
    activeSource.buffer = audio;
    activeSource.connect(gain);
    activeSource.start(start / 1000, from / 1000, (to - from) / 1000);
  } else if (!show) setStatus(5, 'Audio unavailable. Check your browser’s sound settings.');
  document.body.classList.add('listening');
  function step() {
    if (token !== cancelToken) return;
    const passed = Math.max(0, now() - start),
      ms = Math.min(to, from + Math.round(passed));
    if (show) core.frame(ms);
    else if (by('counter'))
      by('counter').textContent = '00:' + String(Math.floor(passed / 1000)).padStart(2, '0');
    if (ms < to) requestAnimationFrame(step);
    else {
      document.body.classList.remove('listening');
      core.ended();
    }
  }
  step();
}
function setVolume(n) {
  vol = n / 100;
  if (gain) gain.gain.setTargetAtTime(vol, ctx.currentTime, 0.01);
  by('volume').innerHTML = xml(n ? 19 : 22);
  by('volume').title = 'Volume ' + n + '%';
  for (const i of $$('[data-volume]')) i.value = n;
  if ($('#popup output')) $('#popup output').textContent = n;
}
/* Window and task views. The same template is used in the demo. */
function frameView(type) {
  const w = document.createElement('section');
  w.className = 'window w' + type;
  w.setAttribute('aria-label', title(type));
  w.setAttribute('role', 'group');
  w.innerHTML =
    '<header class="title">' +
    xml(type) +
    '<b>' +
    title(type) +
    '</b>' +
    '<button aria-label="Minimize" data-c="3" class="min"></button>' +
    '<button aria-label="Maximize" data-c="4" class="max"></button>' +
    '<button aria-label="Close" data-c="2" class="close"></button></header>' +
    '<div class="menus">' +
    ['File', 'Edit', 'View', 'Help']
      .map(
        (m, i) =>
          '<button data-c="7" data-v="' + (i + 2) + '"><u>' + m[0] + '</u>' + m.slice(1) + '</button>',
      )
      .join('') +
    '</div>' +
    '<div class="content"></div><div class="status"><span></span><i class="handle"></i></div>';
  return w;
}
function taskView(type) {
  const button = document.createElement('button');
  button.className = 'task';
  button.innerHTML = xml(type) + '<span>' + title(type) + '</span>';
  button.title = title(type);
  button.dataset.c = 5;
  return button;
}
function place(el, x, y, w, h) {
  Object.assign(el.style, { left: unit(x), top: unit(y), width: unit(w), height: unit(h) });
}
function shell(id, type, flags, x, y, w, h, z) {
  let el = by('w' + id),
    task = by('task' + id);
  if (!type) {
    el?.remove();
    task?.remove();
    return;
  }
  if (!el) {
    el = frameView(type);
    el.id = 'w' + id;
    el.dataset.id = id;
    el.dataset.type = type;
    task = taskView(type);
    task.id = 'task' + id;
    task.dataset.id = id;
    by('windows').append(el);
    $('#bar .tasks').append(task);
  }
  place(el, x, y, w, h);
  el.style.zIndex = z;
  el.hidden = !!(flags & 1);
  el.classList.toggle('maxed', !!(flags & 2));
  el.classList.toggle('active', !!(flags & 4));
  el.classList.toggle('yell', !!(flags & 8));
  task.classList.toggle('pressed', !!(flags & 4));
  el.querySelector('.max').ariaLabel = flags & 2 ? 'Restore' : 'Maximize';
}
function setStatus(id, s) {
  const el = $('#w' + id + ' .status span');
  if (el) el.textContent = s;
}
function draw() {
  const paper = $('#w16 canvas');
  if (!paper) return;
  const view = new Uint8ClampedArray(core.memory.buffer, core.surface(), 640 * 400 * 4);
  paper.getContext('2d').putImageData(new ImageData(view, 640, 400), 0, 0);
}
function tickClock() {
  const now = new Date();
  const opts = { hour: is24 ? '2-digit' : 'numeric', minute: '2-digit', hour12: !is24 };
  const locale = is24 ? 'en-GB' : 'en-US';
  by('clock').textContent = now.toLocaleTimeString(locale, opts);
  by('clock').title = now.toLocaleDateString('en-US', {
    weekday: 'long',
    year: 'numeric',
    month: 'long',
    day: 'numeric',
  });
  if (by('clockBig'))
    by('clockBig').textContent = now.toLocaleTimeString(locale, { ...opts, second: '2-digit' });
}
function paint(id, ptr) {
  const html = str(ptr);
  if (id === -2) {
    by('bios').innerHTML = html;
    return;
  }
  if (id === -1) {
    popup.innerHTML = html;
    decorate(popup);
    placeMenu();
    return;
  }
  const body = $('#w' + id + ' .content');
  if (!body) return;
  body.innerHTML = html;
  decorate(body);
  if (id === 12)
    by('editor').value = get('text', 'It is Wednesday, my dudes.\n\nAAAAAAAAAAAAAAAAAAAAAAAAAA\n');
  if (id === 3) {
    const log = body.querySelector('.chatlog');
    log.scrollTop = log.scrollHeight;
  }
  if (id === 16) draw();
  if (id === 15) tickClock();
}
function note(op) {
  const ed = by('editor');
  if (!ed) return;
  if (!op) {
    const ok = save('text', ed.value);
    setStatus(12, (ok ? 'Saved locally' : 'Session only') + '   •   ' + ed.value.length + ' characters');
    return;
  }
  if (op === 1) {
    download(new Blob([ed.value], { type: 'text/plain;charset=utf-8' }), 'wednesday.txt');
    return;
  }
  ed.focus();
  if (op === 5) {
    const fallback = () => setStatus(12, 'Use Ctrl+V or your system’s Paste command.');
    if (navigator.clipboard?.readText)
      navigator.clipboard
        .readText()
        .then((s) => {
          ed.setRangeText(s, ed.selectionStart, ed.selectionEnd, 'end');
          note(0);
        })
        .catch(fallback);
    else fallback();
    return;
  }
  document.execCommand(['', '', 'undo', 'cut', 'copy', '', 'selectAll'][op]);
}
/* System services: storage, date, downloads, display, sound. */
function device(op, a, b, c) {
  switch (op) {
    case 1:
      if (c === 3) playStartup(b);
      else play(a, b, c);
      break;
    case 2:
      stopAudio();
      break;
    case 3:
      setVolume(a);
      break;
    case 4:
      wall = a;
      desk.className = 'wall' + wall;
      break;
    case 5:
      bin = a;
      save('trash', a);
      layoutIcons();
      break;
    case 7:
      note(a);
      break;
    case 8:
      if (document.fullscreenElement) document.exitFullscreen().catch(() => {});
      else if (root.requestFullscreen)
        root.requestFullscreen().catch(() => setStatus(13, 'Use the browser full-screen shortcut.'));
      break;
    case 9:
      closeMenu();
      break;
    case 10:
      save('volume', a);
      save('wallpaper', b);
      save('flags', c);
      is24 = !!(c & 4);
      tickClock();
      break;
    case 13:
      by('off').hidden = a !== 1;
      break;
    case 14:
      if (a === 3) $('#w16 canvas').toBlob((blob) => download(blob, 'pond.png'));
      else draw();
      break;
    case 15: {
      const d = new Date();
      const first = new Date(d.getFullYear(), d.getMonth() + a, 1);
      return (
        first.getFullYear() * 100000 +
        first.getMonth() * 1000 +
        ((first.getDay() + 6) % 7) * 100 +
        (a ? 0 : d.getDate())
      );
    }
    case 16:
      selected = a;
      for (const it of $$('#icons .desktop-icon')) it.classList.toggle('selected', +it.dataset.app === a);
      break;
    case 18:
      hideMask = b ? hideMask | a : 0;
      save('hide', hideMask);
      layoutIcons();
      break;
    case 20:
      sorted = a;
      moveData = {};
      save('positions', '{}');
      layoutIcons();
      break;
    case 23: {
      chorus = !!a;
      by('demo').innerHTML = chorus ? '■ Stop' : xml(20) + 'Play demo';
      by('demo').dataset.c = chorus ? 11 : 10;
      by('demo').title = chorus ? 'Stop the chorus (Esc)' : 'Play the 23-second demo with sound (F9)';
      if (chorus) {
        by('assistant').style.transform = 'translateY(100%)';
        desk.append(by('assistant'));
      } else {
        by('scene').append(by('assistant'));
        by('assistant').style.transform = 'translateY(100%)';
        drag = null;
      }
      break;
    }
    case 22:
      (a === 12 ? by('editor') : by('msg'))?.focus();
      break;
  }
  return 0;
}
function makeIcons() {
  for (let i = 1; i <= 12; ++i) {
    const button = document.createElement('button');
    button.className = 'desktop-icon';
    button.dataset.app = i;
    button.title = title(i);
    button.ariaLabel = title(i);
    const label = title(i)
      .replace('Network Swamps', 'Network<br>Swamps')
      .replace('Frog Club Online', 'Frog Club<br>Online')
      .replace('Froggy Explorer', 'Froggy<br>Explorer')
      .replace('World of Frogs', 'World of<br>Frogs')
      .replace('Pondamp 2004', 'Pondamp<br>2004');
    button.innerHTML = xml(i, graphic(i, i === 5 || i === 11)) + '<span>' + label + '</span>';
    by('icons').append(button);
    const fi = button.cloneNode(true);
    fi.tabIndex = -1;
    fi.style.left = unit(94 * Math.floor((i - 1) / 7));
    fi.style.top = unit(4 + 95.4 * ((i - 1) % 7));
    by('ficons').append(fi);
  }
  const bar = by('bar').cloneNode(true);
  bar.removeAttribute('id');
  bar.querySelectorAll('[id]').forEach((n) => n.removeAttribute('id'));
  bar.querySelector('[data-c="10"]').remove();
  bar.querySelector('.tray button:last-child').textContent = '4:20 PM';
  by('fbar').replaceWith(bar);
  bar.id = 'fbar';
}
function layoutIcons() {
  const nodes = $$('#icons .desktop-icon');
  if (sorted) nodes.sort((a, b) => a.title.localeCompare(b.title));
  const rows = Math.min(7, Math.max(3, Math.floor((screenH - 5) / 79)));
  const step = Math.min(111, (screenH - 8) / rows);
  const col = screenW < 580 ? 98 : 109;
  by('icons').style.setProperty('--icon-size', unit(clamp(step - 42, 37, 53)));
  let order = 0;
  for (const it of nodes) {
    const a = +it.dataset.app;
    it.hidden = !!((bin | hideMask) & (1 << a));
    if (it.hidden) continue;
    const x = 6 + Math.floor(order / rows) * col,
      y = 9 + (order % rows) * step;
    const [left, top] = Array.isArray(moveData[a]) ? moveData[a] : [x, y];
    place(it, clamp(left, 0, screenW - col), clamp(top, 0, screenH - step + 1), col, step - 1);
    order++;
  }
}
function resize() {
  scale = clamp(innerHeight / 794, 0.83, 1.52);
  if (innerWidth < 640) scale = clamp(innerWidth / 448, 0.76, 1);
  screenW = Math.round(innerWidth / scale);
  screenH = Math.round(innerHeight / scale) - 39;
  if (cinema.hidden) {
    root.style.fontSize = px(scale);
    if (core) {
      core.resize(screenW, screenH);
      layoutIcons();
    }
  } else {
    root.style.fontSize = '1px';
    film.style.transform =
      'translate(-50%,-50%) scale(' + Math.min(innerWidth / 920, innerHeight / 688) + ')';
  }
  closeMenu();
}
function closeMenu() {
  popup.hidden = true;
  menuKind = 0;
  by('bar').querySelector('.start').classList.remove('pressed');
  for (const n of $$('.menuopen')) n.classList.remove('menuopen');
}
function placeMenu() {
  popup.hidden = false;
  popup.className = 'menu' + menuKind;
  const r = trigger?.getBoundingClientRect() || { left: 0, bottom: 0 };
  const { width: w, height: h } = popup.getBoundingClientRect();
  let x = menuPoint?.x ?? r.left,
    y = menuPoint?.y ?? r.bottom;
  if ([1, 9, 10, 11, 12, 13].includes(menuKind)) {
    x = 2;
    y = screenH * scale - h;
    $('#bar .start').classList.add('pressed');
  } else if (menuKind === 8) {
    x = innerWidth - w - 2;
    y = screenH * scale - h - 2;
  }
  popup.style.left = px(clamp(x, 0, innerWidth - w));
  popup.style.top = px(clamp(y, 0, Math.max(0, screenH * scale - h)));
  if (trigger?.closest('.menus')) trigger.classList.add('menuopen');
}
function menu(id, kind, el, point) {
  const old = menuKind,
    prev = trigger;
  closeMenu();
  if (!point && old === kind && prev === el) return;
  trigger = el;
  menuPoint = point;
  menuKind = kind;
  popup.dataset.id = id;
  core.action(id, 7, kind);
}

/* Presentation bindings. No movie frames are used. */
let exitTimer;
function hintExit() {
  by('exit').classList.add('visible');
  clearTimeout(exitTimer);
  exitTimer = setTimeout(() => by('exit').classList.remove('visible'), 1550);
}
function cue(op, a, b, c, d) {
  switch (op) {
    case 0:
      desk.hidden = !!a;
      cinema.hidden = !a;
      cinema.classList.toggle('startup', a === 2);
      cinema.ariaLabel = a === 2 ? 'Starting WednesdayOS' : 'WednesdayOS demo';
      by('exit').textContent = a === 2 ? 'Skip boot   ×' : 'Exit demo   ×';
      by('exit').title = a === 2 ? 'Skip boot (Esc)' : 'Return to desktop (Esc)';
      by('bootSound').hidden = true;
      by('stack').replaceChildren();
      $('#fbar .tasks').replaceChildren();
      by('assistant').style.transform = 'translateY(100%)';
      by('exit').classList.remove('visible');
      by('scene').style.transform = '';
      resize();
      if (!a && b && !matchMedia('(prefers-reduced-motion: reduce)').matches) {
        // Reveal the actual desktop icons. No camera movement or simulated mouse.
        $$('#icons .desktop-icon:not([hidden])').forEach((icon, i) => {
          if (i)
            icon.animate([{ visibility: 'hidden' }, { visibility: 'visible' }], {
              duration: i * 122,
              easing: 'steps(1,end)',
            });
        });
      }
      break;
    case 1:
      scene = a;
      for (const [i, n] of ['bios', 'boot', 'playback', 'error'].entries()) by(n).hidden = i !== a;
      by('credit').hidden = a < 2;
      cinema.classList.toggle('finished', a === 3);
      break;
    case 2:
      for (const [i, n] of [...by('ficons').children].entries()) {
        n.hidden = i >= a;
        n.classList.toggle('selected', i === 8 && !!c);
      }
      by('scene').style.transform =
        'translate(' +
        px((-222 * b) / 1000) +
        ',' +
        px((-314 * b) / 1000) +
        ') scale(' +
        (1 + (2.96 * b) / 1000) +
        ')';
      break;
    case 3: {
      const n = by('cursor');
      n.style.left = unit(a * 2);
      n.style.top = unit(b * 2);
      n.style.width = unit(11 + (d < 9067 ? (39 * c) / 1000 : 0));
      break;
    }
    case 4:
      by('assistant').style.transform = 'translateY(' + (100 - a / 10) + '%)';
      $('#assistant div').style.visibility = b ? 'visible' : 'hidden';
      $('#assistant span').style.transform = c ? 'rotate(-13deg)' : 'none';
      break;
    case 5:
      by('boot').style.opacity = a / 1000;
      $('#loader div').style.transform = 'translateX(' + unit(-38 + (219 * ((b * 2.7) % 1000)) / 1000) + ')';
      break;
  }
}
function stamp(id, red, x, y, w, h) {
  let el = by('stamp' + id);
  if (!el) {
    el = frameView(9);
    el.id = 'stamp' + id;
    el.classList.add('active');
    if (red) el.classList.add('yell');
    el.querySelector('.content').innerHTML = '<div class="portrait"><span class="dude pic1"></span></div>';
    el.querySelector('.status span').textContent = 'it is wednesday';
    by('stack').append(el);
    if (id < 3) $('#fbar .tasks').append(taskView(9));
  }
  place(el, x * 2, y * 2, w * 2, h * 2);
}
function command(id, c, v, el = null) {
  if (c === 7) {
    menu(id, v, el);
    return;
  }
  if (c === 20 && v === -3) sendText(by('url').value);
  if (c === 21) sendText(by('msg').value);
  core.action(id, c, v);
}
function pointOnCanvas(n, e) {
  const r = n.getBoundingClientRect();
  return [
    clamp(Math.round(((e.clientX - r.left) * 640) / r.width), 0, 639),
    clamp(Math.round(((e.clientY - r.top) * 400) / r.height), 0, 399),
  ];
}
function startPointer(e) {
  unlock();
  lastTouch = e.pointerType === 'touch' || e.pointerType === 'pen';
  if (!cinema.hidden || !by('off').hidden) return;
  const t = e.target,
    icon = t.closest('.desktop-icon'),
    win = t.closest('.window');
  if (!t.closest('#popup,[data-c="7"]')) closeMenu();
  if (e.button !== 0) return;
  if (win) core.focus(idOf(win));
  if (icon) core.action(0, 30, +icon.dataset.app);
  else if (!t.closest('#popup')) core.action(0, 30, 0);
  if (t.tagName === 'CANVAS') {
    const [x, y] = pointOnCanvas(t, e);
    core.stroke(x, y, x, y, 1);
    draw();
    drag = { what: 'paint', el: t, x, y };
    t.setPointerCapture(e.pointerId);
    e.preventDefault();
    return;
  }
  const head = t.closest('.title'),
    handle = t.closest('.handle');
  if ((!head && !handle && !icon) || win?.classList.contains('maxed') || t.closest('.title button')) return;
  const el = icon || win;
  const [x, y, w, h] = ['left', 'top', 'width', 'height'].map((k) => parseFloat(el.style[k]));
  drag = {
    what: icon ? 'icon' : handle ? 'size' : 'move',
    el,
    x,
    y,
    w,
    h,
    sx: e.clientX,
    sy: e.clientY,
    moved: false,
    pid: e.pointerId,
  };
}
function movePointer(e) {
  if (!cinema.hidden) {
    if (e.pointerType === 'mouse') hintExit();
    return;
  }
  if (!drag) return;
  const t = drag,
    d = t.el;
  if (t.what === 'paint') {
    const [x, y] = pointOnCanvas(d, e);
    core.stroke(t.x, t.y, x, y, 0);
    draw();
    t.x = x;
    t.y = y;
    return;
  }
  const dx = Math.round((e.clientX - t.sx) / scale),
    dy = Math.round((e.clientY - t.sy) / scale);
  if (!t.moved && Math.abs(dx) + Math.abs(dy) < 5) return;
  if (!t.moved && d.isConnected) {
    try {
      d.setPointerCapture(t.pid);
    } catch {}
  }
  t.moved = true;
  if (t.what === 'icon') {
    const x = clamp(t.x + dx, 0, screenW - t.w),
      y = clamp(t.y + dy, 0, screenH - t.h);
    place(d, x, y, t.w, t.h);
    moveData[+d.dataset.app] = [x, y];
  } else if (t.what === 'move') {
    core.drag(idOf(d), clamp(t.x + dx, 0, screenW - t.w), clamp(t.y + dy, 0, screenH - t.h), t.w, t.h);
  } else core.drag(idOf(d), t.x, t.y, t.w + dx, t.h + dy);
}
let suppressClick = false;
function endPointer() {
  if (drag?.moved) {
    if (drag.what === 'icon') save('positions', JSON.stringify(moveData));
    suppressClick = true;
    setTimeout(() => (suppressClick = false), 100);
  }
  drag = null;
}
function click(e) {
  if (suppressClick) return;
  const el = e.target;
  if (!by('off').hidden) {
    by('off').hidden = true;
    command(0, 29, 2);
    return;
  }
  if (!cinema.hidden) {
    if (el.closest('#exit') || scene === 3 || scene === 4) command(0, 11, 0);
    else if (core.running() === 2) unlock();
    else hintExit();
    return;
  }
  const icon = el.closest('.desktop-icon');
  if (icon) {
    if (lastTouch || e.detail === 0 || e.detail === 2)
      command(0, +icon.dataset.app === 9 ? 8 : 1, +icon.dataset.app);
    return;
  }
  const key = el.closest('[data-c]');
  if (!key) return;
  command(idOf(key), +key.dataset.c, +(key.dataset.v || 0), key);
}
function context(e) {
  if (e.target.closest('input,textarea')) return;
  e.preventDefault();
  if (!cinema.hidden) return;
  const icon = e.target.closest('.desktop-icon'),
    win = e.target.closest('.window');
  const p = { x: e.clientX, y: e.clientY };
  if (icon) {
    core.action(0, 30, +icon.dataset.app);
    menu(0, 7, icon, p);
  } else if (win) {
    core.focus(idOf(win));
    menu(idOf(win), 15, win, p);
  } else menu(0, 6, null, p);
}
function keypress(e) {
  unlock();
  if (!by('off').hidden) {
    e.preventDefault();
    by('off').hidden = true;
    command(0, 29, 2);
    return;
  }
  const key = e.key,
    id = core.active(),
    action = (c, v = 0) => {
      e.preventDefault();
      command(id, c, v);
    };
  if (core.running()) {
    if (key === 'F9' && core.running() === 2) {
      e.preventDefault();
      command(0, 11, 0);
      command(0, 10, 0);
      return;
    }
    if (scene === 3 || scene === 4 || key === 'Escape') {
      e.preventDefault();
      command(0, 11, 0);
    }
    return;
  }
  if (key === 'Escape' && !e.ctrlKey) {
    if (chorus) action(11);
    else if (!popup.hidden) closeMenu();
    else action(30);
    return;
  }
  if (key === 'F9') return action(10);
  if (key === 'F1') return action(1, 18);
  if (e.ctrlKey && key === 'Escape') {
    e.preventDefault();
    menu(0, 1, $('#bar .start'));
    return;
  }
  if (e.ctrlKey && key.toLowerCase() === 's' && id === 12) return action(19, 0);
  if (e.ctrlKey && key.toLowerCase() === 'z' && id === 16) return action(25, 1);
  if (e.ctrlKey && key.toLowerCase() === 'z' && id === 11) return action(23, -1);
  if (e.ctrlKey && key.toLowerCase() === 'n' && (id === 9 || id >= 19)) return action(37);
  if (e.target === by('msg') && key === 'Enter') return action(21);
  if (e.target === by('url') && key === 'Enter') return action(20, -3);
  if (e.target.closest('input,textarea')) return;
  if (selected && key === 'Delete') return action(17, selected);
  if (selected && key === 'Enter' && !e.target.closest('button')) return action(1, selected);
  if (id === 4) {
    const d = ['ArrowLeft', 'ArrowUp', 'ArrowRight', 'ArrowDown', ' '].indexOf(key);
    if (d >= 0) return action(22, d + 1);
  }
  if (key === 'F2' && (id === 4 || id === 11)) return action(24, id);
  if (key === 'F4' && e.altKey && id > 0) return action(2);
}
async function boot() {
  document.body.insertAdjacentHTML('afterbegin', artDefs);
  decorate(document);
  ['dude0', 'dude1', 'dude2', 'meadow'].forEach((k) => {
    const i = new Image();
    i.src = window.pictures?.[k] || k + '.webp';
    i.decode().catch(() => {});
  });
  const wasm = await WebAssembly.instantiate(await asset('os.wasm'), {
    env: { shell, paint, status: (id, p) => setStatus(id, str(p)), device, cue, stamp, sample },
  });
  core = wasm.instance.exports;
  try {
    moveData = JSON.parse(get('positions', '{}')) || {};
  } catch {}
  hideMask = +get('hide', 0);
  makeIcons();
  resize();
  core.init(
    screenW,
    screenH,
    +get('volume', 62),
    +get('wallpaper', 0),
    +get('flags', 1),
    +get('trash', 0),
    Date.now() | 1,
  );
  setInterval(tickClock, 1000);
  tickClock();
  window.addEventListener('resize', resize);
  window.addEventListener('pointerdown', startPointer);
  window.addEventListener('pointermove', movePointer);
  window.addEventListener('pointerup', endPointer);
  window.addEventListener('pointercancel', endPointer);
  window.addEventListener('blur', () => {
    drag = null;
    closeMenu();
  });
  window.addEventListener('click', click);
  window.addEventListener('dblclick', (e) => {
    if (e.target.closest('.title') && !e.target.closest('button') && cinema.hidden)
      command(idOf(e.target), 4, 0);
  });
  window.addEventListener('input', (e) => {
    if (e.target.matches('[data-volume]')) command(0, 12, +e.target.value);
    if (e.target.id === 'editor') note(0);
  });
  window.addEventListener('contextmenu', context);
  window.addEventListener('keydown', keypress);
  by('loading').remove();
}
boot().catch((err) => {
  by('loading').textContent = 'WednesdayOS could not start. ' + err.message;
  console.error(err);
});
