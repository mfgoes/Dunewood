#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
ffmpeg="${FFMPEG:-ffmpeg}"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
out=../../Dunewood-Developer-Pack/assets/visuals
clang++ -O3 -ffast-math -std=c++17 rings.cpp -o "$tmp/rings"
"$tmp/rings" 800 240 0 240 8 | "$ffmpeg" -loglevel error -stats -f rawvideo -s 800x800 -pix_fmt rgb24 -framerate 24 -i - -vf "gblur=sigma=0.65" -c:v libx264 -threads 3 -crf 20 -pix_fmt yuv420p -movflags +faststart -an -y "$tmp/rings.mp4"
"$ffmpeg" -loglevel error -i "$tmp/rings.mp4" -frames:v 1 -quality 91 -y "$tmp/rings.webp"
mv "$tmp/rings.mp4" "$tmp/rings.webp" "$out/"
