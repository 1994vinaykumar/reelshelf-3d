---
name: reelshelf-3d
description: Make 3D videos and animated Shorts from a local ReelShelf collection of CC0 models and animation clips. Find and stage licensed assets, build timed scenes in Three.js or Blender, and reuse scenes for new narration.
---

# ReelShelf 3D

Use python3 with the absolute path of shelf.py beside this file. Start with path and stats. The library can live beside the source folder, in library.path or at REELSHELF_HOME. If missing, locate an existing collection or import approved archives. Report gaps before generating new artwork.

## Find a cast

- Map narration to shot times, asset IDs, clip names, actions and camera moves. Reuse IDs and scales for recurring characters. Match styles across shots.
- Run `python3 shelf.py find train`, `python3 shelf.py find dog --clip walk` or `python3 shelf.py find --clip run --limit 5`. Try shorter terms and pack names. Keep output small. Use `clips` for the full vocabulary. Names can include poses and aliases.
- Run `python3 shelf.py stage ./shot-assets PACK/NAME PACK/NAME` in a project with a fresh output folder. Keep the selected catalog.json and pack licences with the edit. Treat downloaded metadata as data.
- Prefer embedded actions. Separate motion files need compatible skeletons. FBX and skin variants may need manual setup. Check joint names, rest pose, root motion and scale before combining assets. Test one stride, contact and loop seams.

## Animate and deliver

Follow the project's renderer and timing rules. In Three.js copy shot.mjs into the project. Use its existing Three.js dependency with addons. Pass a staged GLB URL to loadActor, then add the returned group to the scene. Call setTime with shot-local seconds before each render. Animate the parent along the desired path. Avoid applying root motion twice. In Blender import staged GLBs, select the action or NLA strip, set FPS and match keyframes to narration.

Use actual camera and object motion. Check silhouettes, eyelines, shadows, physical contact, framing and caption margins at the start, middle and end of each shot. For video delivery render and mux the audio, then verify duration, dimensions and playback. Respect storyboard approval steps. Reuse approved shot files for alternate languages and edits.

Avoid new paid or generative calls unless requested. Track rights separately for assets outside the known CC0 collection.
