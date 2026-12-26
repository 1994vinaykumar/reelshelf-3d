# One Fox. Three Worlds.

[![One Fox. Three Worlds.](poster.jpg)](https://github.com/1994vinaykumar/reelshelf-3d/releases/download/v1.0.0/ReelShelf-3D-Demo.mp4)

[Download the film](https://github.com/1994vinaykumar/reelshelf-3d/releases/download/v1.0.0/ReelShelf-3D-Demo.mp4) · [Try the offline viewer](https://github.com/1994vinaykumar/reelshelf-3d/releases/download/v1.0.0/ReelShelf-3D-Viewer.zip)

The same fox appears in every shot. Its six movements come from a single GLB, `kenney-cube-pets/animal-fox`. To try another movement, unzip the viewer, open **Browse-ReelShelf.html** in a WebGL 2 browser, select the fox and choose **dance**.

| Time | Shot | What to look for |
| --- | --- | --- |
| 0–8 s | Pine Trail | The fox tilts its head, then runs as the camera swings behind it. |
| 8–14 s | Coral Quay | The camera rises above the pier before the fox jumps through the second gate. |
| 14–22 s | Lunar Relay | A hover loop carries the fox past spacecraft and a ringed planet. |
| 22–26 s | Clip preview | A motion graphic compares idle, run, jump and wave on the same model. |
| 26–30 s | End card | The counts describe a full 60-pack import. This example needs only the 22 included models. |

## Render your own copy

Start in the repository root. Keep the demo alongside [shelf.py](../shelf.py) and [shot.mjs](../shot.mjs). Use Bash, Python 3.9 or later with venv, Node.js 22 or later with npm, a C++17 compiler available as `c++`, and FFmpeg with libx264 and AAC. Tested on macOS.

```sh
cd demo
npm ci --ignore-scripts
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install numpy scipy
bash film.sh
```

The script verifies the sample, copies the parent shot helper into this folder, then renders four segments in parallel on the CPU. It replaces generated files here, including the local copy of `shot.mjs`, intermediate binaries, audio and video. The finished **ReelShelf-3D-Demo.mp4** runs for 720 frames at 24 fps, in 1920 × 1080 with stereo audio. System fonts and encoder versions can change the output.

## Change a shot

- [bake.mjs](bake.mjs) uses Three.js and ReelShelf to sample each clip. Keep the [model order](assets.txt) intact because the scene uses numeric indices.
- [worlds.hpp](worlds.hpp) sets the scenery and camera moves. [render.cpp](render.cpp) draws the geometry at 2880 × 1620 before FFmpeg downsamples it. This renderer is tailored to these flat-colour models.
- [type.mjs](type.mjs) and [titles.hpp](titles.hpp) draw and time the titles. [score.py](score.py) synthesizes the original music and sound effects.

The models come from Kenney’s [Cube Pets](https://kenney.nl/assets/cube-pets), [Nature Kit](https://kenney.nl/assets/nature-kit), [Pirate Kit](https://kenney.nl/assets/pirate-kit), [Watercraft Kit](https://kenney.nl/assets/watercraft-kit) and [Space Kit](https://kenney.nl/assets/space-kit). Each [pack folder](assets/packs) includes its CC0 notice and source record. The demo code uses the repository’s [MIT licence](../LICENSE).
