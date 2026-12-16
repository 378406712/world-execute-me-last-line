<p align="right"><a href="README.md">简体中文</a> · <b>English</b></p>

<a href="docs/cover.png"><img src="docs/gallery/en/overture.jpg" width="100%" alt="The Last Line. Five beats for me. The sixth is yours."></a>

<p align="center"><strong>The Last Line</strong> · Mili — world.execute(me);<br><sub>Unofficial fan music video · 03:36.950 · 1080p60</sub></p>

<p align="center"><a href="docs/story.en.md"><b>Story</b></a> ✦ <a href="docs/分镜总览.jpg"><b>89 shots</b></a> ✦ <a href="docs/插画集.md"><b>Art gallery</b></a> ✦ <a href="docs/制作手记.md"><b>Making of (中文)</b></a></p>

<p align="center"><img src="docs/gallery/score.svg" width="86%" alt=""></p>

<h2 align="center">Six beats with Astra</h2>

<p align="center"><strong>Later, Astra would give anything to hear you play a wrong note again.</strong></p>

<p align="center">You were always half a beat late, so she held the fifth note a little longer.<br>After that rainy night, the sixth beat came in right on time.</p>

<p align="center"><sub>Choose an illustration to read the chapter.</sub></p>

<p align="center">
<a href="docs/story.en.md#half-a-beat-late"><img src="docs/gallery/en/ch01.jpg" width="32%" alt="Half a Beat Late"></a>
<a href="docs/story.en.md#one-more-time"><img src="docs/gallery/en/ch02.jpg" width="32%" alt="One More Time"></a>
<a href="docs/story.en.md#undelivered"><img src="docs/gallery/en/ch03.jpg" width="32%" alt="Undelivered"></a>
</p>

<p align="center">
<a href="docs/story.en.md#execute"><img src="docs/gallery/en/ch04.jpg" width="32%" alt="Execute"></a>
<a href="docs/story.en.md#a-rest"><img src="docs/gallery/en/ch05.jpg" width="32%" alt="A Rest"></a>
<a href="docs/story.en.md#the-last-line"><img src="docs/gallery/en/ch06.jpg" width="32%" alt="The Last Line"></a>
</p>

## From keyboard to storyboard

Production notes and player controls are in Chinese.

[Shot list](docs/镜头表.md) · [CSV](docs/镜头表.csv) · [Narration cues](docs/星空版独白.txt) · [12 animation studies](docs/小样版本.md)

`00:27` [Starlit piano](src/reply.h#L7-L48) — A white note circles the piano and splits into two stars.

`02:47` [Falling glass](src/vanish.h#L1-L44) — Each shard turns on its own axis, revealing a pair of hands at the keys.

`03:22` [Paper crane](src/cut.h#L396-L438) — The cursor waits half a beat. The final semicolon unfolds its wings.

<details>
<summary><strong>Explore the storyboard and step through the film</strong></summary>

Download the repository and open the [storyboard handbook](docs/分镜手册.html) in a browser. Its 89 stills are embedded. Search by shot or filter by chapter.

For playback, choose a local copy of the film in the [frame viewer](docs/逐帧分镜.html). Enter a frame number, step with the arrow keys, or press Space to play. You can also switch to half speed and turn on Astra’s monologue. Both viewers look for `../成片/最后一行_最终版_1080p60.mp4` relative to the repository root.

**Flash warning** — Rapid flashes, red light and shattering glass appear from 02:16 to 03:02.

</details>

<details>
<summary><strong>Rendering and local builds</strong></summary>

The [production notes](docs/制作手记.md) cover the opening piano frame, the moonlit lake, the reconnection sequence and six revised cuts. The [build guide](docs/制作手记.md#本地复现) lists dependencies, asset paths and commands.

The repository includes [artwork](docs/素材索引.md), fonts, rendering code and shot data. A complete render also requires local footage, audio, lyrics and intermediate clips that are excluded from this repository.

</details>

## Credits

Music and vocals by **Mili** · Video by **一路向北 (Clover)** · Selected illustrations by [ZHFred](https://space.bilibili.com/3546634625484882).

<details>
<summary>Tools, references, fonts and permissions</summary>

- This unofficial fan video uses GPT-6.3-Astra and AI-assisted illustration and animation. The dragon girl, the rainy-night conversation and the ending are our interpretation of the song.
- The dialogue and timing draw on Nyankomint’s [lyric video project](https://github.com/Nyankomintsu/world-execute-me-lyric-mv) and [video](https://www.bilibili.com/video/BV186pc65E68). The [timing data](https://github.com/Nyankomintsu/world-execute-me-lyric-mv/blob/93ac63775ee58b33ff102167514f2603a48940cc/data/lyric_timing.json) comes with an [MIT license](LICENSE-Nyankomint).
- Typefaces include [Ma Shan Zheng](assets/fonts/mashanzheng-OFL.txt) and [Cinzel Decorative](assets/fonts/cinzeldecorative-OFL.txt). The hair ornament and interface graphics reference the [OpenAI mark from Simple Icons](https://github.com/simple-icons/simple-icons/blob/12.0.0/icons/openai.svg).
- Licenses cover only their respective files. Check permissions separately before publishing artwork, music, lyrics, characters, logos or footage.

</details>

<a href="assets/image/moonlake-red-thread.png"><img src="docs/gallery/en/ending.jpg" width="100%" alt="This time, she takes a breath."></a>
