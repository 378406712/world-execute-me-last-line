#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
clang++ -Isrc -std=c++17 -O3 -Wno-deprecated-declarations -fobjc-arc -Wno-c++11-narrowing -framework Metal -framework Foundation -framework CoreGraphics -framework ImageIO src/anim.mm -o .work/anim
.work/anim 7495 7745 1 | ffmpeg -v error -xerror -y -f rawvideo -pix_fmt bgra -s 1920x1080 -r 60 -i - -i ../星线流转小样/星线流转_局部预览.mp4 -map 0:v -map 1:a -vf 'scale=out_color_matrix=bt709,format=yuv420p' -c:v libx264 -crf 14 -preset veryfast -colorspace bt709 -color_trc bt709 -color_primaries bt709 -c:a copy -movflags +faststart 银线旋转_局部预览.mp4
