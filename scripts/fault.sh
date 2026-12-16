#!/bin/bash
# Source frames 8100–8879 map to 140–153 seconds before the cover is inserted.
set -euo pipefail
cd "$(dirname "$0")/.."
bash scripts/build.sh
mkdir -p .work/final
.work/anim 8100 8880 1 | ffmpeg -nostdin -v error -xerror -y \
  -f rawvideo -pix_fmt bgra -s 1920x1080 -r 60 -i - \
  -vf 'scale=out_color_matrix=bt709,format=yuv420p,setsar=1' \
  -c:v libx264 -preset veryfast -crf 10 -g 60 -colorspace bt709 \
  -color_primaries bt709 -color_trc bt709 .work/final/fault.mp4
