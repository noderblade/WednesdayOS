// Run the actual binary, with the seven browser calls collected in memory.
import { readFileSync } from 'node:fs';
import assert from 'node:assert/strict';
import { Script } from 'node:vm';
const read = (n) => readFileSync('dist/' + n);
new Script(read('icons.js').toString() + '\n' + read('host.js').toString());
const module = new WebAssembly.Module(read('os.wasm'));
const windows = new Map(),
  html = new Map(),
  calls = [],
  stamps = [],
  scenes = [],
  sounds = [],
  states = [];
let os;
function string(ptr) {
  const v = new Uint8Array(os.memory.buffer);
  return new TextDecoder().decode(v.subarray(ptr, v.indexOf(0, ptr)));
}
os = new WebAssembly.Instance(module, {
  env: {
    shell(i, t, f, x, y, w, h, z) {
      if (!t) windows.delete(i);
      else windows.set(i, { t, f, x, y, w, h, z });
    },
    paint(i, p) {
      html.set(i, string(p));
    },
    status(i, p) {
      states[i] = string(p);
    },
    device(...a) {
      calls.push(a);
      return a[0] === 15 ? 202611116 : 0;
    },
    cue(op, a) {
      if (op === 1) scenes.push(a);
    },
    stamp(...a) {
      stamps.push(a);
    },
    sample(n, p) {
      const data = new Int16Array(os.memory.buffer, p, n);
      assert.ok(data.some((v) => v !== 0));
      sounds.push(n);
    },
  },
}).exports;
const act = os.action;
os.init(1280, 742, 60, 0, 1, 0, 1234);
// Just opening the URL must never open a window or trigger the full movie.
assert.equal(os.active(), -1);
assert.equal(os.running(), 2);
assert.match(html.get(-2), /fetching/);
assert.deepEqual(calls.at(-1), [1, 0, 5767, 3]);
os.frame(1667);
assert.match(html.get(-2), /WED_32/);
os.frame(2533);
os.frame(5766);
assert.equal(os.running(), 2);
assert.deepEqual(scenes, [0, 1]);
os.frame(5767);
assert.equal(os.running(), 0);
os.frame(23061);
assert.equal(stamps.length, 0);
assert.equal(windows.size, 0);
act(0, 1, 9);
assert.equal(os.active(), 9);
// Restart, a delayed background tab, skip, and power-on.
act(0, 29, 2);
assert.equal(windows.size, 0);
assert.equal(os.running(), 2);
os.frame(25000);
assert.equal(os.running(), 0);
assert.equal(stamps.length, 0);
act(0, 29, 1);
act(0, 29, 2);
assert.equal(os.running(), 2);
act(0, 11, 0);
assert.equal(os.running(), 0);
assert.equal(windows.size, 0);
scenes.length = 0;
act(0, 1, 9);
assert.equal(os.active(), 9);
assert.equal(string(os.name(9)), 'My Dudes');
os.drag(9, 88, 99, 380, 302);
assert.equal(windows.get(9).x, 88);
act(9, 4, 0);
assert.equal(windows.get(9).w, 1280);
act(9, 4, 0);
assert.equal(windows.get(9).w, 380);
act(9, 3, 0);
assert.ok(windows.get(9).f & 1);
act(9, 5, 0);
for (let id = 1; id <= 18; id++) {
  act(0, 1, id);
  assert.equal(os.active(), id);
  assert.ok(html.get(id).length > 20, string(os.name(id)));
  for (let i = 2; i <= 5; i++) {
    act(id, 7, i);
    assert.match(html.get(-1), /button/);
  }
}
assert.ok(sounds.length > 0);
assert.match(html.get(15), /December 2026/);
assert.match(html.get(11), /Moves/);
const original = html.get(11);
act(11, 23, 448);
assert.match(html.get(11), /Moves &nbsp;1/);
act(11, 23, -1);
assert.equal(html.get(11), original);
for (let n = 0; n < 150; n++) act(11, 23, 448);
for (let n = 0; n < 150; n++) act(11, 23, -1);
assert.match(html.get(11), /Moves &nbsp;54/);
act(4, 22, 2);
act(4, 24, 4);
assert.match(html.get(4), /Lives 3/);
const px = new Uint32Array(os.memory.buffer, os.surface(), 640 * 400);
assert.equal(px[0], 0xffffffff);
os.stroke(0, 0, 639, 399, 1);
assert.equal(px[0], 0xff000000);
assert.equal(px.at(-1), 0xff000000);
act(16, 25, 1);
assert.ok(px.every((v) => v === 0xffffffff));
new Uint8Array(os.memory.buffer, os.input(), 2048).set(new TextEncoder().encode('<p>frog 🐸</p>\0'));
act(3, 21, 0);
assert.match(html.get(3), /&lt;p&gt;frog 🐸/);
act(6, 20, 1);
assert.match(html.get(6), /Gran Chaco/);
act(6, 20, -1);
assert.match(html.get(6), /FROG.NET/);
act(0, 17, 12);
assert.match(html.get(7), /wednesday.txt/);
act(0, 16, 12);
assert.match(html.get(7), /empty/);
act(0, 9, 0);
assert.equal(os.active(), -1);
act(0, 9, 0);
act(0, 10, 0);
for (let t = 0; t <= 23060; t += 10) os.frame(t);
assert.deepEqual(scenes, [0, 1, 2, 3, 4, 3]);
assert.equal(stamps.length, 40);
assert.deepEqual(stamps[0], [0, 0, 69, 10, 138, 120]);
assert.deepEqual(stamps.at(-1), [31, 1, 0, 0, 460, 326]);
act(0, 11, 0);
assert.equal(os.running(), 0);
for (let n = 0; n < 8; n++) {
  const before = windows.size;
  act(0, 8, 0);
  os.frame(9067);
  assert.equal(windows.size, before + 1);
  os.frame(11767);
  assert.equal(windows.size, before + 11);
  act(44, 2, 0);
  os.frame(19000);
  assert.equal(windows.size, before + 31);
  assert.ok(!windows.has(44));
  assert.equal(windows.get(75).t, 9);
  os.frame(21267);
  assert.equal(windows.get(75).w, 1280);
  if (n % 2) os.frame(21500);
  act(0, 11, 0);
  assert.equal(windows.size, before);
}
os.resize(360, 580);
for (const w of windows.values()) assert.ok(w.x >= 0 && w.x + w.w <= 360 && w.h <= 580);
assert.equal(WebAssembly.Module.imports(module).length, 7);
console.log(
  'OK: cold boot, restart, skip, suspended tab, 18 programs, desktop, sound generation, file shortcuts, paint, cards, escaping, 32 windows, 8 resizes, final screen, interactive chorus and cleanup.',
);
