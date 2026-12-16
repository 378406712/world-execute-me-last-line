#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/../../成片"
v=最后一行_最终版_1080p60.mp4
ffmpeg -y -v error -xerror -ss 27.016667 -t 3 -i "$v" -ss 49.016667 -t 4 -i "$v" -ss 56.016667 -t 4 -i "$v" -ss 129.916667 -t 6.1 -i "$v" -ss 160.016667 -t 10 -i "$v" -ss 173.516667 -t 5.1 -i "$v" -filter_complex '[0:v][0:a][1:v][1:a][2:v][2:a][3:v][3:a][4:v][4:a][5:v][5:a]concat=n=6:v=1:a=1[v][a]' -map '[v]' -map '[a]' -r 60 -c:v libx264 -crf 16 -preset veryfast -colorspace bt709 -c:a aac -b:a 256k -movflags +faststart 最终版_六段速览.mp4
