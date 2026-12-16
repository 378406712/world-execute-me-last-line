#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p .work/final
clang++ -std=c++17 -O3 -ffast-math -fblocks src/dust.cpp -o .work/dust
# Preserve the RGB to YUV conversion and encoder settings of the original intro.
.work/dust < ../本地素材/星空开场/base.raw | ffmpeg -nostdin -v error -xerror \
  -f rawvideo -pix_fmt rgb24 -s 1920x1080 -r 60 -i - \
  -vf 'scale=out_color_matrix=bt709,format=yuv420p' -f rawvideo - | \
  ffmpeg -nostdin -v error -xerror -y -f rawvideo -pix_fmt yuv420p -s 1920x1080 -r 60 -i - \
  -c:v libx264 -preset veryfast -crf 13 -colorspace bt709 -video_track_timescale 15360 .work/final/lake.mp4
