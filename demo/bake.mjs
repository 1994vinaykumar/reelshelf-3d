// Evaluate the actual ReelShelf actors. Bake flat palette triangles for the CPU renderer.
import { readFileSync, openSync, closeSync, writeSync } from 'node:fs';
import { loadActor } from './shot.mjs';
import { PNG } from 'pngjs';
import { Vector3, Vector2, Box3 } from 'three';
globalThis.self = globalThis;
globalThis.ProgressEvent = class {};
globalThis.createImageBitmap = async (blob) => PNG.sync.read(Buffer.from(await blob.arrayBuffer()));
const assets = JSON.parse(readFileSync('assets/catalog.json'));
const out = openSync('actors.bin', 'w');
let id = 0;
function save(actor, t) {
  actor.setTime(t);
  actor.group.updateMatrixWorld(true);
  let triangles = [];
  const v = new Vector3(),
    uv = new Vector2();
  actor.group.traverse((mesh) => {
    if (!mesh.isMesh || !mesh.visible) return;
    const g = mesh.geometry,
      m = mesh.material,
      idx = g.index;
    if (mesh.isSkinnedMesh) mesh.skeleton.update();
    for (let i = 0; i < (idx ? idx.count : g.attributes.position.count); i += 3) {
      const tri = [];
      uv.set(0, 0);
      for (let j = i; j < i + 3; j++) {
        const k = idx ? idx.getX(j) : j;
        mesh.getVertexPosition(k, v).applyMatrix4(mesh.matrixWorld);
        tri.push(v.x, v.y, v.z);
        if (m.map) {
          uv.x += g.attributes.uv.getX(k) / 3;
          uv.y += g.attributes.uv.getY(k) / 3;
        }
      }
      if (m.map) {
        const im = m.map.image;
        m.map.transformUv(uv);
        const index =
          4 *
          (Math.min(im.height - 1, Math.floor(uv.y * im.height)) * im.width +
            Math.min(im.width - 1, Math.floor(uv.x * im.width)));
        if (im.data[index + 3] < 100) continue;
        tri.push(...im.data.slice(index, index + 3));
      } else tri.push(...m.color.toArray().map((c) => Math.sqrt(c) * 255));
      triangles.push(...tri);
    }
  });
  const a = Float32Array.from([triangles.length / 12, ...triangles]);
  if (a.some((x) => !Number.isFinite(x))) throw Error('Non-finite actor geometry');
  writeSync(out, a);
  id++;
  return a[0];
}
const url = (k) =>
  'data:model/gltf-binary;base64,' + readFileSync('assets/' + assets[k].path).toString('base64');
for (let i = 0; i < assets.length; i++) {
  const actor = await loadActor(url(i), { height: 1 });
  console.log(
    id,
    assets[i].name,
    save(actor, 0),
    new Box3()
      .setFromObject(actor.group, true)
      .getSize(new Vector3())
      .toArray()
      .map((n) => n.toFixed(2))
      .join(' '),
  );
  actor.dispose();
}
for (const clip of ['head-tilt', 'run', 'jump', 'hover', 'wave', 'idle']) {
  const actor = await loadActor(url(0), { clip, height: 1 });
  console.log(id, clip, actor.duration);
  for (let i = 0; i < 48; i++) save(actor, (actor.duration * i) / 48);
  actor.dispose();
}
closeSync(out);
