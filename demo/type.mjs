import { createCanvas, GlobalFonts } from '@napi-rs/canvas';
import { openSync, writeSync, closeSync } from 'node:fs';
const file = openSync('titles.bin', 'w'),
  mint = '#6bffda',
  white = '#fffdf3',
  amber = '#ffb245',
  ink = '#061527';
const has = (f) => GlobalFonts.families.some((x) => x.family === f);
const display = has('Impact') ? 'Impact' : 'DejaVu Sans',
  sans = has('Avenir Next') ? 'Avenir Next' : 'DejaVu Sans',
  mono = has('Menlo') ? 'Menlo' : 'DejaVu Sans Mono';
let ctx;
function make(w, h, func) {
  const c = createCanvas(w, h);
  ctx = c.getContext('2d');
  func();
  writeSync(file, new Uint32Array([w, h]));
  writeSync(file, ctx.getImageData(0, 0, w, h).data);
}
function label(str, x, y, size, color = white, font = sans, weight = 700, width) {
  ctx.font = weight + ' ' + size + 'px "' + font + '"';
  ctx.fillStyle = color;
  if (width) {
    ctx.save();
    ctx.translate(x, y);
    ctx.scale(width / ctx.measureText(str).width, 1);
    ctx.fillText(str, 0, 0);
    ctx.restore();
  } else ctx.fillText(str, x, y);
}
function panel(x, y, w, h, r, color) {
  ctx.fillStyle = color;
  ctx.beginPath();
  ctx.roundRect(x, y, w, h, r);
  ctx.fill();
}
function mark(x, y, size) {
  ctx.save();
  ctx.translate(x, y);
  ctx.scale(size / 100, size / 100);
  for (let i = 2; i >= 0; i--) {
    ctx.fillStyle = [mint, '#2bbab4', '#227689'][i];
    ctx.beginPath();
    ctx.moveTo(0, 26 + 21 * i);
    ctx.lineTo(49, 1 + 21 * i);
    ctx.lineTo(98, 26 + 21 * i);
    ctx.lineTo(49, 51 + 21 * i);
    ctx.fill();
  }
  ctx.fillStyle = ink;
  ctx.beginPath();
  ctx.moveTo(39, 14);
  ctx.lineTo(69, 26);
  ctx.lineTo(39, 38);
  ctx.fill();
  ctx.restore();
}
make(940, 140, () => {
  mark(0, 24, 76);
  label('ReelShelf 3D', 98, 81, 51, white, sans, 800, 320);
  panel(458, 46, 2, 38, 0, '#aabdbf');
  label('DEMO  /  01', 500, 75, 26, mint, mono, 600);
});
for (const [str, width, c] of [
  ['ONE FOX.', 595, white],
  ['THREE WORLDS.', 787, mint],
]) {
  make(900, 228, () => label(str, 0, 190, 215, c, display, 400, width));
}
make(830, 110, () => {
  panel(0, 14, 66, 5, 1, amber);
  label('6 clips    /    22 models    /    5 packs', 0, 78, 36, white, sans, 600, 640);
});
for (let i = 0; i < 3; i++)
  make(795, 166, () => {
    panel(0, 0, 591, 150, 24, '#071324df');
    panel(21, 21, 108, 108, 16, [mint, amber, '#c9a5ff'][i]);
    label('0' + (i + 1), 41, 100, 61, ink, display, 400, 69);
    label(['PINE TRAIL', 'CORAL QUAY', 'LUNAR RELAY'][i], 156, 71, 50, white, sans, 850, [285, 324, 359][i]);
    label(
      ['NATURE KIT', 'PIRATE KIT   +   WATERCRAFT', 'SPACE KIT'][i],
      159,
      111,
      22,
      [mint, amber, '#c9a5ff'][i],
      mono,
      700,
    );
  });
for (const name of ['RUN', 'JUMP', 'HOVER', 'IDLE', 'WAVE'])
  make(520, 92, () => {
    panel(0, 0, 500, 82, 41, '#081626e6');
    panel(24, 23, 36, 36, 18, mint);
    label('animal-fox', 83, 53, 29, white, mono, 700);
    label('/', 288, 52, 29, '#92abbf', mono);
    label(name, 337, 53, 29, mint, mono, 700);
  });
make(911, 790, () => {
  label('REELSHELF 3D    /    CLIP PREVIEW', 0, 56, 28, mint, mono, 700);
  label('Pick a clip.', 0, 204, 130, white, sans, 800, 640);
  label('kenney-cube-pets/animal-fox', 4, 274, 31, '#aac4d5', mono, 400);
  for (let i = 0; i < 4; i++) {
    let y = 333 + i * 106;
    panel(0, y, 702, 91, 14, '#172c41');
    label('0' + (i + 1), 34, y + 58, 29, '#81a7bb', mono, 400);
    label(['Idle', 'Run', 'Jump', 'Wave'][i], 118, y + 60, 40, '#d1dfe6');
    label(['1.00 s', '0.25 s', '1.00 s', '1.25 s'][i], 540, y + 57, 26, '#96b7cc', mono, 400);
  }
});
for (let i = 0; i < 4; i++)
  make(720, 99, () => {
    panel(0, 0, 702, 91, 14, mint);
    label('0' + (i + 1), 34, 58, 29, ink, mono, 500);
    label(['Idle', 'Run', 'Jump', 'Wave'][i], 118, 60, 40, ink);
    label(['1.00 s', '0.25 s', '1.00 s', '1.25 s'][i], 540, 57, 26, ink, mono, 600);
  });
make(1050, 720, () => {
  mark(0, 2, 110);
  label('FREE  /  OPEN SOURCE', 145, 76, 32, mint, mono, 700);
  label('ReelShelf', 0, 277, 163, white, sans, 850, 739);
  label('3D', 775, 277, 163, mint, sans, 850, 198);
  label('A local 3D library for Codex', 6, 370, 54, white, sans, 600, 782);
  panel(6, 420, 926, 2, 0, '#385465');
  label('5,696 models', 6, 492, 42, amber, sans, 700, 293);
  label('188 animated', 362, 492, 42, white, sans, 700, 292);
  label('60 packs', 720, 492, 42, white, sans, 700, 204);
  panel(6, 558, 939, 101, 18, mint);
  label('github.com/1994vinaykumar/reelshelf-3d', 35, 622, 38, ink, mono, 700, 881);
});
closeSync(file);
