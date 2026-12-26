import { AnimationMixer, Box3, Group, Vector3, LoopOnce } from 'three';
import { GLTFLoader } from 'three/addons/loaders/GLTFLoader.js';

/** Positive Y is up. Place and rotate the returned group. */
export async function loadActor(url, {height, clip, loop = true} = {}) {
  const { scene, animations } = await new GLTFLoader().loadAsync(url);
  const group = new Group(), pivot = new Group();
  pivot.add(scene);
  group.add(pivot);
  const box = new Box3().setFromObject(scene, true);
  if (box.isEmpty()) throw new Error('No visible model in ' + url);
  const center = box.getCenter(new Vector3());
  pivot.position.set(-center.x, -box.min.y, -center.z);
  if (height !== undefined) {
    const h = box.max.y - box.min.y;
    if (!(h > 0 && height > 0)) throw new Error('Invalid model or target height');
    group.scale.setScalar(height / h);
  }
  const mixer = new AnimationMixer(scene);
  const action = clip === undefined ? null : animations.find(a => a.name === clip);
  if (clip !== undefined && !action) throw new Error('Unknown clip ' + clip);
  const track = action && mixer.clipAction(action);
  if (track) {
    if (!loop) { track.setLoop(LoopOnce, 1); track.clampWhenFinished = true; }
    track.play();
  }
  function setTime(seconds) {
    if (!Number.isFinite(seconds) || seconds < 0) throw new Error('Invalid shot time');
    if (track) {
      track.reset().play();
      mixer.setTime(seconds);
    }
  }
  function dispose() {
    group.removeFromParent();
    mixer.stopAllAction();
    mixer.uncacheRoot(scene);
    const resources = new Set();
    scene.traverse(o => {
      if (o.geometry) resources.add(o.geometry);
      if (o.skeleton) resources.add(o.skeleton);
      for (const mat of [o.material].flat().filter(Boolean)) {
        resources.add(mat);
        for (const t of Object.values(mat)) if (t?.isTexture) resources.add(t);
      }
    });
    for (const item of resources) item.dispose();
  }
  return { group, setTime, dispose, clips: animations.map(a => a.name), duration: action?.duration || 0 };
}
