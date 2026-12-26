#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
python3 ../shelf.py --root assets verify
cp ../shot.mjs ./shot.mjs
python3 score.py
# Run inside the demo folder. Render four pieces independently, then concatenate.
c++ -std=c++17 -O3 -ffast-math render.cpp -o render
node bake.mjs
node type.mjs
height=1620
export LC_ALL=C
chunk(){
 ./render "$height" "$1" "$2" | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 2880x1620 -framerate 24 -i - \
 -vf "scale=1920:1080:flags=lanczos:out_color_matrix=bt709:out_range=tv,format=yuv420p" \
 -color_primaries bt709 -color_trc bt709 -colorspace bt709 -c:v libx264 -crf 16 -preset veryfast -threads 3 -g 48 -an "part-$1.mp4"
}
chunk 0 192 & a=$!
chunk 192 336 & b=$!
chunk 336 528 & c=$!
chunk 528 720 & d=$!
for job in "$a" "$b" "$c" "$d"; do wait "$job"; done
printf "file 'part-%s.mp4'\n" 0 192 336 528 > cuts.txt
ffmpeg -v error -y -f concat -safe 0 -i cuts.txt -c copy video.mp4
ffmpeg -v error -y -i video.mp4 -i score.wav -map 0:v:0 -map 1:a:0 -c:v copy -c:a aac -b:a 192k -ar 48000 \
  -metadata title='One Fox. Three Worlds. | ReelShelf 3D' -metadata artist='ReelShelf 3D' -movflags +faststart ReelShelf-3D-Demo.mp4
