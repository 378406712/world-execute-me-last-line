#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
clang++ -Isrc -std=c++17 -O3 -Wno-deprecated-declarations -fobjc-arc -Wno-c++11-narrowing -framework Metal -framework Foundation -framework CoreGraphics -framework ImageIO src/anim.mm -o .work/anim
base=../电流合奏小样/电流合奏_27秒小样_1080p60.mp4
{ .work/anim 7500 7860 1; .work/anim 9300 9900 1; } | ffmpeg -v error -xerror -y -f rawvideo -s 1920x1080 -pix_fmt bgra -r 60 -i - -i "$base" -filter_complex '[0:v]scale=out_color_matrix=bt709,format=yuv420p,setsar=1[new];[1:v]trim=end_frame=660,setpts=PTS-STARTPTS[pre];[pre][new]concat=n=2:v=1:a=0[v]' -map '[v]' -map 1:a -c:a copy -c:v libx264 -crf 15 -preset veryfast -r 60 -colorspace bt709 -color_trc bt709 -color_primaries bt709 -movflags +faststart -metadata title='镜中第六拍 · 星线成徽' 星线成徽_27秒小样_1080p60.mp4
