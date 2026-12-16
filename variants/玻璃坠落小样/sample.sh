#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
clang++ -Isrc -std=c++17 -O3 -Wno-deprecated-declarations -fobjc-arc -Wno-c++11-narrowing -framework Metal -framework Foundation -framework CoreGraphics -framework ImageIO src/anim.mm -o .work/anim
base=../星线成徽小样/星线成徽_27秒小样_1080p60.mp4
ffmpeg -y -v error -i "$base" -map 0:v -c copy -f segment -segment_times 23.41 -reset_timestamps 1 .work/v%d.mp4
.work/anim 9685 9900 1 | ffmpeg -v error -xerror -y -f rawvideo -pix_fmt bgra -s 1920x1080 -r 60 -i - -vf 'scale=out_color_matrix=bt709,format=yuv420p' -c:v libx264 -crf 14 -preset veryfast -colorspace bt709 -color_trc bt709 -color_primaries bt709 .work/end.mp4
printf 'file v0.mp4\nduration 23.416667\nfile end.mp4\n' > .work/join
ffmpeg -v error -y -f concat -safe 0 -i .work/join -i "$base" -map 0:v -map 1:a -c copy -metadata title='镜中第六拍 · 玻璃坠落' -movflags +faststart 玻璃坠落_27秒小样_1080p60.mp4
ffmpeg -v error -y -i .work/end.mp4 -ss 23.416667 -t 3.583333 -i "$base" -map 0:v -map 1:a -c:v copy -c:a aac -b:a 256k -movflags +faststart 玻璃坠落_局部预览.mp4
