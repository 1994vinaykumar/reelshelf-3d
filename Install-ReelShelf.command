#!/bin/bash
set -eu
cd "$(dirname "$0")"
base="$(pwd -P)"
root="${REELSHELF_HOME:-$(dirname "$base")/ReelShelf}"
dest="${REELSHELF_SKILLS:-$HOME/.agents/skills}/reelshelf-3d"
if [ -e "$dest" ] || [ -L "$dest" ]; then
  echo "An installation already exists at $dest. No changes made."
  exit 1
fi
if [ ! -f "$root/catalog.json" ]; then
  python3 shelf.py --root "$root" import "${REELSHELF_DOWNLOADS:-$HOME/Downloads}"
fi
python3 shelf.py --root "$root" verify
mkdir -p "$(dirname "$dest")"
mkdir "$dest"
cp SKILL.md shelf.py shot.mjs packs.json LICENSE "$dest/"
(cd "$root" && pwd -P) > "$dest/library.path"
python3 "$dest/shelf.py" stats
echo "ReelShelf 3D installed at $dest. Keep your model library in $root."
