<p align="right"><b>简体中文</b> · <a href="README.en.md">English</a></p>

<p align="center">
  <a href="docs/cover.png"><img src="docs/gallery/overture.jpg" width="100%" alt="最后一行 · world.execute(me);　白龙少女伏在钢琴前，纸鹤沿着红线飞向琴键。前五拍归我。第六拍归你。"></a>
</p>

<p align="center">
  <strong>最后一行</strong>　·　Mili「world.execute(me);」<br>
  <sub>非官方同人 MV　 ·　 03:36.950　 ·　 1080p60</sub>
</p>

<p align="center">
  <a href="docs/story.md"><b>读故事</b></a> &nbsp;✦&nbsp; <a href="docs/分镜总览.jpg"><b>89 镜</b></a> &nbsp;✦&nbsp; <a href="docs/插画集.md"><b>插画集</b></a> &nbsp;✦&nbsp; <a href="docs/制作手记.md"><b>制作手记</b></a>
</p>

<p align="center"><img src="docs/gallery/score.svg" width="86%" alt=""></p>

<h2 align="center">Astra 的六拍</h2>

<p align="center">
  <strong>后来，Astra 很想再听你弹错一次。</strong>
</p>

<p align="center">
  你总慢半拍，她就把第五个音多留一会儿。<br>
  雨夜过后，第六拍忽然准了。
</p>

<p align="center"><sub>点击插画，翻到对应章节</sub></p>

<p align="center">
  <a href="docs/story.md#一迟到的那半拍"><img src="docs/gallery/ch01.jpg" width="32%" alt="第一章 · 迟到的那半拍"></a>
  <a href="docs/story.md#二再来一次"><img src="docs/gallery/ch02.jpg" width="32%" alt="第二章 · 再来一次"></a>
  <a href="docs/story.md#三未送达"><img src="docs/gallery/ch03.jpg" width="32%" alt="第三章 · 未送达"></a>
</p>

<p align="center">
  <a href="docs/story.md#四execute"><img src="docs/gallery/ch04.jpg" width="32%" alt="第四章 · EXECUTE"></a>
  <a href="docs/story.md#五空一拍"><img src="docs/gallery/ch05.jpg" width="32%" alt="第五章 · 空一拍"></a>
  <a href="docs/story.md#六最后一行"><img src="docs/gallery/ch06.jpg" width="32%" alt="第六章 · 最后一行"></a>
</p>

## 从琴键到分镜

[镜头表](docs/镜头表.md) · [CSV](docs/镜头表.csv) · [独白时间轴](docs/星空版独白.txt) · [12 版小样](docs/小样版本.md)

`00:27`　[星空琴台](src/reply.h#L7-L48)　白色音符绕过琴身，分成两点星光。

`02:47`　[碎镜坠落](src/vanish.h#L1-L44)　镜片各自翻转，背后露出一双弹琴的手。

`03:22`　[分号化鹤](src/cut.h#L396-L438)　光标停了半拍，最后一个分号展开翅膀。

<details>
<summary><strong>打开交互分镜与逐帧播放器</strong></summary>

下载仓库后，用浏览器打开 <a href="docs/分镜手册.html">分镜手册</a>。手册内嵌 89 张静帧，可以按章节筛选、搜索镜头或读故事。

播放片段需要本地正片。打开 [逐帧分镜](docs/逐帧分镜.html)，选择视频后可输入帧号，用方向键逐帧查看、空格播放，也可切换半速和画外独白。两个页面默认读取 `../成片/最后一行_最终版_1080p60.mp4`，路径以仓库根目录为准。

**闪光提示**　02:16–03:02 有快速闪动、红光和碎镜。

</details>

<details>
<summary><strong>查看渲染流程与本地复现条件</strong></summary>

[制作手记](docs/制作手记.md) 记录了钢琴首帧、月湖开场、重连段和六组镜头的实现。[本地复现](docs/制作手记.md#本地复现) 列出素材路径、依赖和合成命令。

仓库提供[插画与素材索引](docs/素材索引.md)、字体、渲染源码和镜头数据。正片、原音轨、完整歌词与部分合成素材保留在本地，单独下载仓库无法直接生成完整 MV。

</details>

## 署名与致谢

原曲与演唱 **Mili**　·　制作 **一路向北**　·　部分插画来自 B 站 UP 主 [ZHFred](https://space.bilibili.com/3546634625484882)。

<details>
<summary>制作工具、参考作品、字体与素材许可</summary>

- 歌曲、演唱与录音为 Mili 的《world.execute(me);》。本作是一路向北制作的非官方同人 MV，使用 GPT-6.3-Astra 及 AI 辅助绘图与动画。白龙少女、雨夜对话与结局是本片对歌词的演绎。
- 对话形式与时间参考 Nyankomint 的 [world-execute-me-lyric-mv](https://github.com/Nyankomintsu/world-execute-me-lyric-mv) 和[原视频](https://www.bilibili.com/video/BV186pc65E68)。[参考时间数据](https://github.com/Nyankomintsu/world-execute-me-lyric-mv/blob/93ac63775ee58b33ff102167514f2603a48940cc/data/lyric_timing.json)随附 [MIT 许可](LICENSE-Nyankomint)。
- 中文手写字使用 [Ma Shan Zheng](assets/fonts/mashanzheng-OFL.txt)，英文重点词使用 [Cinzel Decorative](assets/fonts/cinzeldecorative-OFL.txt)。发饰及界面图形参考 [Simple Icons 的 OpenAI 徽记](https://github.com/simple-icons/simple-icons/blob/12.0.0/icons/openai.svg)。
- 插画包含创作者提供的原图和项目制作素材。上列参考项目及字体许可仅适用于相应文件。公开使用插画、音乐、歌词、角色、标记或影片片段前，请分别确认授权。

</details>

<p align="center">
  <a href="assets/image/moonlake-red-thread.png"><img src="docs/gallery/ending.jpg" width="100%" alt="月湖红线 · 这一次，轮到她轻轻吸一口气。execution complete."></a>
</p>
