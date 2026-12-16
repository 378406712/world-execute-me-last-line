#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
for item in audio/mili-world-execute-me.m4a video/white-dragon-pv-v15.mp4 lyrics/world-execute-me.en-zh.txt; do
  test -s "../本地素材/$item" || { echo "缺少 ../本地素材/$item ，请按 README 准备本地输入" >&2; exit 1; }
done
mkdir -p .work
python3 src/prepare.py
python3 src/audio.py
clang++ -Isrc -std=c++17 -O3 -Wno-deprecated-declarations -fobjc-arc -Wno-c++11-narrowing -framework Metal -framework Foundation -framework CoreGraphics -framework ImageIO src/anim.mm -o .work/anim
