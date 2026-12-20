#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
ffmpeg="${FFMPEG:-ffmpeg}"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
out=../../Dunewood-Developer-Pack/assets/visuals
clang++ -std=c++17 -O3 -ffast-math landscape.cpp -o "$tmp/landscape"
"$tmp/landscape" 1280 360 0 360 10 | "$ffmpeg" -hide_banner -loglevel error -stats -f rawvideo -pix_fmt rgb24 -s 1280x720 -framerate 24 -i - -vf "gblur=sigma=0.65" -c:v libx264 -threads 3 -preset fast -crf 21 -pix_fmt yuv420p -movflags +faststart -an -y "$tmp/dunes.mp4"
"$ffmpeg" -loglevel error -i "$tmp/dunes.mp4" -frames:v 1 -quality 90 -y "$tmp/dunes.webp"
mv "$tmp/dunes.mp4" "$tmp/dunes.webp" "$out/"
