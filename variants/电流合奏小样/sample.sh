#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
clang++ -Isrc -std=c++17 -O3 -Wno-deprecated-declarations -fobjc-arc -Wno-c++11-narrowing -framework Metal -framework Foundation -framework CoreGraphics -framework ImageIO src/anim.mm -o .work/anim
base=../碎镜徽记小样/碎镜徽记_27秒小样_1080p60.mp4
ffmpeg -y -v error -i "$base" -map 0:v -c copy -f segment -segment_times 3,7 -reset_timestamps 1 .work/v%d.mp4
.work/anim 2640 2880 1 | ffmpeg -v error -xerror -y -f rawvideo -s 1920x1080 -pix_fmt bgra -r 60 -i - -vf 'scale=out_color_matrix=bt709,format=yuv420p' -c:v libx264 -crf 14 -preset veryfast -colorspace bt709 -color_trc bt709 -color_primaries bt709 .work/signal.mp4
printf 'file v0.mp4\nduration 3\nfile signal.mp4\nduration 4\nfile v2.mp4\n' > .work/join
ffmpeg -v error -y -f concat -safe 0 -i .work/join -i "$base" -map 0:v -map 1:a -c copy -metadata title='镜中第六拍 · 电流合奏' -movflags +faststart 电流合奏_27秒小样_1080p60.mp4
