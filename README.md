# 最后一行 · world.execute(me);

![最后一行封面](docs/cover.png)

Mili 原曲与演唱　·　一路向北制作　·　非官方同人 MV

她能把城市拨回千年以前，却等不到一条回信。第六拍响起时，Astra 以为那个人回来了。

[读故事](docs/story.md) · [浏览 89 镜](docs/镜头表.md) · [分镜总览](docs/分镜总览.jpg) · [素材索引](docs/素材索引.md) · [小样沿革](docs/小样版本.md)

## 观看与交互

全片 03:36.950，1920 × 1080，60 fps。02:16–03:02 含快速闪动、红光和碎镜。

下载仓库后用浏览器打开 [分镜手册](docs/分镜手册.html)。可以按章节筛选、搜索镜头或读故事。静帧内嵌在页面中。点击镜头可播放片段，缺少视频时可手动选择本地正片。[逐帧分镜](docs/逐帧分镜.html) 支持直接输入帧号、左右键前后查看、空格播放、半速和画外独白。两个页面默认从仓库同级的成片目录读取《最后一行_最终版_1080p60.mp4》。

![六段修订画面](docs/六段预览.jpg)

## 首帧与重连镜头

F0 仅显示一帧钢琴封面（约 16.7 毫秒），F1 切入月湖，左下角不再重复显示制作署名。钢琴封面和片尾保留原署名。同一张图嵌入 MP4 作为封面。音频和独白同步顺延一帧。

02:20–02:33 的背景按每张插画的出入时间独立缓动。OFFLINE 前后由琴房叠化到俯拍，再过渡至纸鹤背后的白龙与琴。计时圈、重试文字和纸鹤保留原节拍。见 [场景代码](src/scenes.h) 和 [局部渲染脚本](scripts/fault.sh)。

## 六段修改

帧号从 0 开始，表中包含末帧。原曲时间加 301 帧（约 5.017 秒）对应正片时间。音频和独白字幕保留自三图替换版。

| 正片位置 | 帧号 | 画面与实现 |
|---|---|---|
| 00:27.017–00:30.017 | 1621–1800 | 星空琴台、双星与单环，见 [reply.h](src/reply.h) |
| 00:49.017–00:53.017 | 2941–3180 | 双手合奏，交流转直流，见 [motion.h](src/motion.h) |
| 00:56.017–00:59.933 | 3361–3595 | 上海倒回古神殿，最后 5 帧衔接原片，见 [anim.metal](src/anim.metal) |
| 02:09.933–02:16.017 | 7796–8160 | 前 250 帧取自星丝成徽，之后接回神座指尖，见 [cage.h](src/cage.h) 和 [threads.h](src/threads.h) |
| 02:40.017–02:50.017 | 9601–10200 | 镜片翻转、红瞳到玻璃坠落，见 [vanish.h](src/vanish.h) |
| 02:54.683–02:57.567 | 10481–10653 | 红色从指尖沿五线谱传开，见 [cut.h](src/cut.h) |

## 本地复现

仓库包含渲染源码、插画与字体、交互页面、镜头数据和小样源码差异。视频、音源、完整歌词、逐秒图版及缓存保留在本地。精确合成使用已经批准的小样，需要以下四个本地文件。路径从仓库根目录起算。

```text
../版本档案/成片/最后一行_星屑鼓点版_三图替换_1080p60.mp4
../版本档案/星格徽记小样/星格徽记_27秒小样_1080p60.mp4
../版本档案/星丝成徽小样/星丝成徽_局部预览.mp4
../版本档案/音符渐红小样/音符渐红_小样_1080p60.mp4
```

[开场渲染脚本](scripts/lake.sh) 使用同级目录下的 `../本地素材/星空开场/base.raw`（1672 × 941，RGB24）。[星屑动画](src/dust.cpp) 在 F1–F250 直接使用署名淡出后的湖面，保留水波、曲名与星屑，F251 接回原视频。

重绘重连段需要 macOS、Metal 和 Xcode 命令行工具。将自备素材放在仓库同级的本地素材目录中，文件为 audio/mili-world-execute-me.m4a、lyrics/world-execute-me.en-zh.txt（每行英文|中文，共 129 行）、video/white-dragon-pv-v15.mp4。

安装 FFmpeg、ffprobe 和 Python 3，在仓库目录执行下列命令。脚本会更新同名输出。图版使用 macOS 的 Menlo 字体。

```bash
python3 -m pip install -r requirements.txt
python3 scripts/final.py
python3 scripts/compare.py
bash scripts/highlights.sh
python3 scripts/book.py
python3 scripts/frames_final.py
python3 scripts/review.py
```

[合成脚本](scripts/final.py) 按关键帧拆分底片，在无法直接拼接的边界段做高质量重编码，其余视频包直接复制。星格徽记的 27 秒为五段剪辑，F655–659 已进入神座镜头。合成时让时钟段回到原片结尾，并在正片 F7796 开始使用新版徽记。合成器检查逐帧时间戳、原音轨与字幕包摘要，并完整解码。对照脚本对 13,017 帧逐一比较缩小后的亮度画面。

运行 `bash scripts/build.sh` 编译渲染器。源码帧号比正片少 301 帧。以下命令仅渲染银线成徽，无音轨。

```bash
.work/anim 7495 7745 1 | ffmpeg -f rawvideo -pix_fmt bgra -s 1920x1080 -r 60 -i - -vf 'scale=out_color_matrix=bt709,format=yuv420p' -c:v libx264 -crf 14 .work/mark.mp4
```

## 署名与素材说明

- 歌曲、演唱与录音为 Mili 的《world.execute(me);》。本作是一路向北制作的非官方同人 MV，使用 GPT-6.3-Astra 及 AI 辅助绘图与动画。白龙少女、雨夜对话与结局是本片对歌词的演绎。
- 对话形式与时间参考 Nyankomint 的 [world-execute-me-lyric-mv](https://github.com/Nyankomintsu/world-execute-me-lyric-mv) 和[原视频](https://www.bilibili.com/video/BV186pc65E68)。[参考时间数据](https://github.com/Nyankomintsu/world-execute-me-lyric-mv/blob/93ac63775ee58b33ff102167514f2603a48940cc/data/lyric_timing.json)随附 [MIT 许可](LICENSE-Nyankomint)。
- 中文手写字使用 [Ma Shan Zheng](assets/fonts/mashanzheng-OFL.txt)，英文重点词使用 [Cinzel Decorative](assets/fonts/cinzeldecorative-OFL.txt)。发饰及界面图形参考 [Simple Icons 的 OpenAI 徽记](https://github.com/simple-icons/simple-icons/blob/12.0.0/icons/openai.svg)。
- 插画包含创作者提供的原图和项目制作素材。上列参考项目及字体许可仅适用于相应文件。公开使用插画、音乐、歌词、角色、标记或影片片段前，请分别确认授权。

## 素材出处与致谢

- 部分插图取自 B 站 UP 主 [ZHFred](https://space.bilibili.com/3546634625484882)，谨此致谢。
