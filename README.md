# ReelShelf 3D

Reuse a cast, props and animation clips across narrated videos. Search a local library, stage only the models you need and play their animations at specific timestamps in Three.js.

[![One Fox. Three Worlds. An animated fox races through a forest, across a harbour and into orbit.](demo/preview.webp)](https://github.com/1994vinaykumar/reelshelf-3d/releases/download/v1.0.0/ReelShelf-3D-Demo.mp4)

**[Download the film with sound · 30s · 1080p](https://github.com/1994vinaykumar/reelshelf-3d/releases/download/v1.0.0/ReelShelf-3D-Demo.mp4)** · [Explore the 22 models offline](https://github.com/1994vinaykumar/reelshelf-3d/releases/download/v1.0.0/ReelShelf-3D-Viewer.zip) · [Rebuild the film](demo/README.md)

## Try the fox

Unzip the viewer and open **Browse-ReelShelf.html** in a WebGL 2 browser. Select **animal fox** and switch from **idle** to **run**, **jump** or **wave**. Drag to change the camera angle.

With a checkout and Python 3.9+, you can also search the included sample straight away.

```sh
python3 shelf.py --root demo/assets verify
python3 shelf.py --root demo/assets find fox --clip run
```

## Build a larger library

A full import of the 60 pinned packs produced **5,710 distinct files** during testing. That included 5,696 GLB models, 10 motion files and four FBX files. Of those models, 188 contained animations. The 173 distinct clip names include poses and naming variants. Identical files share a catalogue entry while each original pack keeps its own skins and licence.

Download any of the archives linked in [packs.json](packs.json) from [Kenney](https://kenney.nl/assets/category:3D) or [KayKit](https://github.com/KayKit-Game-Assets). Keep their original names. For KayKit choose Code → Download ZIP. Each archive is pinned to a SHA-256 digest. Check the new licence and source before updating any digest.

```sh
python3 shelf.py import ~/Downloads
python3 shelf.py verify
python3 shelf.py stats
python3 shelf.py find train
python3 shelf.py find --clip walk --limit 3
```

Models live in a sibling directory called ReelShelf. Set REELSHELF_HOME to select a different location. Import skips absent archives and records conversion errors in issues.json. Keep the originals. The importer handles the listed archives only. Files with identical output bytes appear once in the catalogue. Colour variants can still be separate items.

On macOS open Install-ReelShelf.command or run `bash Install-ReelShelf.command` from a reviewed checkout. It imports if needed, verifies the library and copies the skill into ~/.agents/skills/reelshelf-3d. Existing installations are left alone. Keep the library in place. To remove the skill, remove that skill folder.

## Optional offline viewer

Use Node.js and npm to build the viewer once after importing. The search and staging commands work with Python alone.

```sh
npm install --no-save --no-package-lock three@0.187.0 esbuild@0.28.0
python3 gallery.py
```

Open **Browse-ReelShelf.html** in the generated ReelShelf folder with a WebGL2 browser. Search for a model or action, select a clip and drag to orbit. Copy the ID into a shot brief. Keep the HTML file next to its gallery directory. Rebuild after importing new packs. The viewer caches a second copy of the GLB data in local scripts and reads one pack at a time. It has no server or cloud dependency. Open FBX models separately in Blender.

## Build a shot

Try “Use $reelshelf-3d to create a vertical tracking shot of a running animal. Use my existing narration and keep the caption area clear.”

Use an exact ID from search to stage a new folder, e.g. `python3 shelf.py stage shot-assets kenney-car-kit/ambulance`. The output contains selected files, catalogue and rights records. Use a Three.js project that resolves three and three/addons/ imports. Serve the project over localhost and point loadActor at the staged GLB.

```js
import { loadActor } from './shot.mjs'
const car = await loadActor('./shot-assets/packs/kenney-car-kit/ambulance.glb', {height: 2.5})
scene.add(car.group)
function frame(t) {
  car.setTime(t)
  car.group.position.z = -8 + 3 * t
  renderer.render(scene, camera)
}
```

Use the clip option with an exact embedded clip name. The helper fits the initial bounding box, grounds the model and exposes playback controls. Call dispose when finished. Supply the camera, lighting, encoder and audio in your production tool. No automatic retargeting between skeletons. Poses and aliases can occur among clip names. Separate skin variants may need material setup. FBX sources require an FBX-capable tool.

## Checks

Run `python3 -m unittest -v` for the offline importer and demo tests. Run `python3 shelf.py verify` to check local checksums, pack records, embedded buffers, image references and animation channel targets. Review contact, texture appearance and animation timing in the shot itself.

## Rights

The code is MIT licensed. The demo includes 22 CC0 models by [Kenney](https://kenney.nl/), with source records and licences in [demo/assets/packs](demo/assets/packs). The referenced packs carry their own CC0 notices. Check source and licence records for each addition to your library. No artist endorsement is implied.
