#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
clang++ -Isrc -std=c++17 -O3 -Wno-deprecated-declarations -fobjc-arc -Wno-c++11-narrowing -framework Metal -framework Foundation -framework CoreGraphics -framework ImageIO src/anim.mm -o .work/anim
base=../玻璃坠落小样/玻璃坠落_27秒小样_1080p60.mp4
ffmpeg -y -v error -i "$base" -map 0:v -c copy -f segment -segment_times 10.91,15.08 -reset_timestamps 1 .work/v%d.mp4
.work/anim 7495 7745 1 | ffmpeg -v error -xerror -y -f rawvideo -pix_fmt bgra -s 1920x1080 -r 60 -i - -vf 'scale=out_color_matrix=bt709,format=yuv420p' -c:v libx264 -crf 14 -preset veryfast -colorspace bt709 -color_trc bt709 -color_primaries bt709 .work/cube.mp4
printf 'file v0.mp4\nduration 10.916667\nfile cube.mp4\nduration 4.166667\nfile v2.mp4\n' > .work/join
ffmpeg -v error -y -f concat -safe 0 -i .work/join -i "$base" -map 0:v -map 1:a -c copy -metadata title='镜中第六拍 · 星格徽记' -movflags +faststart 星格徽记_27秒小样_1080p60.mp4
ffmpeg -v error -y -i .work/cube.mp4 -ss 10.916667 -t 4.166667 -i "$base" -map 0:v -map 1:a -c:v copy -c:a aac -b:a 256k -movflags +faststart 星格徽记_局部预览.mp4
