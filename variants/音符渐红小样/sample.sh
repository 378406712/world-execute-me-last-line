#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
clang++ -Isrc -std=c++17 -O3 -Wno-deprecated-declarations -fobjc-arc -Wno-c++11-narrowing -framework Metal -framework Foundation -framework CoreGraphics -framework ImageIO src/anim.mm -o .work/anim
base=../成片/最后一行_星屑鼓点版_三图替换_1080p60.mp4
.work/anim 10180 10353 1 | ffmpeg -v error -y -f rawvideo -pix_fmt bgra -s 1920x1080 -r 60 -i - -ss 173.5 -t 5.1 -i "$base" -filter_complex "[0:v]scale=in_range=full:out_range=tv:out_color_matrix=bt709,format=yuv420p,setsar=1[new];[1:v]trim=end_frame=70,setpts=PTS-STARTPTS[pre];[1:v]trim=start_frame=243,setpts=PTS-STARTPTS[post];[pre][new][post]concat=n=3:v=1:a=0[v]" -map '[v]' -map 1:a -r 60 -c:v libx264 -preset veryfast -crf 14 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:a aac -b:a 320k -movflags +faststart 音符渐红_小样_1080p60.mp4
