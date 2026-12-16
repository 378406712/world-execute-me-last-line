from pathlib import Path
import json,os
os.chdir(Path(__file__).resolve().parents[1])
voice=[s.split(maxsplit=2) for s in Path('docs/星空版独白.txt').read_text().splitlines()]
beats=[
['星屑落进电源',277,278,293],['一只环，两颗音符',1638,1667,1694,1709,1722,1736,1750,1764,1774],
['空键晚了半拍',2969,2997,3025,3052,3080,3107,3121,3151],['上海与古神殿',3372,3432,3491,3546,3587],
['第一次副歌',3854,3883,3910],['星丝成徽',7795,7884,7906,7931,7963,8003,8044,8076],['第九至十二次重试',9614,9642,9670,9698,9726,9753,9781,9809,9824],
['镜中第六拍',9985,10011,10031,10044,10058,10086,10113,10127,10144],['音符渐红',10480,10560,10594,10602,10640,10652],['两枚袖扣',11040],['最后一行',12136,12154,12265]]
# Beat markers and voice cues use the master clock before the cover.
beats=[[label,*[f+1 for f in frames]] for label,*frames in beats]
beats.insert(0,['钢琴封面',0,1])
beats.insert(7,['重连与纸鹤',8629,8644,8655,8848,8875,8885,9054])
voice=[[float(a)+1/60,float(b)+1/60,text] for a,b,text in voice]
Path('../成片/最终版_逐帧分镜.html').write_text('''<!doctype html><html lang="zh"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>最后一行 · 逐帧分镜</title>
<style>
*{box-sizing:border-box}body{margin:0 auto;max-width:1536px;background:#090b16;color:#ecedff;font:15px system-ui;padding:3vw}header,footer,.row{display:flex;align-items:center;gap:12px;flex-wrap:wrap}header{justify-content:space-between;margin-bottom:18px}h1{font:normal 30px Songti SC,serif;margin:0}small,footer{color:#a4aac9}main{display:grid;grid-template-columns:minmax(0,1fr) 292px;gap:26px}video{display:block;background:black;width:100%;aspect-ratio:16/9}button{font:inherit;background:#171b30;color:#d5dbf6;padding:9px 14px;border:1px solid #2b314e;border-radius:6px;cursor:pointer}button:hover,button.on{background:#a6e9f5;color:#101529}aside button{display:flex;justify-content:space-between;width:100%;border:0;border-bottom:1px solid #25283d;border-radius:0;background:none;padding:13px 8px}b,time{font:14px ui-monospace,monospace}aside b{opacity:.75}#line{height:42px;display:flex;align-items:center;justify-content:center;color:#ffdbab;background:#101324}input{accent-color:#a6e9f5;width:100%;margin:14px 0}#marks{margin-top:18px;gap:6px}#marks button{font:13px monospace;padding:7px 9px}footer{font-size:13px;margin-top:22px}time{margin-left:auto;color:#a6e9f5} @media(max-width:850px){main{grid-template-columns:1fr}body{padding:16px}header{gap:6px}h1{font-size:24px}}
</style>
<header><h1>最后一行　·　逐帧分镜</h1><small>world.execute(me);　 /　 Mili　　1080p　60 fps</small></header>
<main><section><div class="row" style="padding-bottom:12px"><select id="shots" aria-label="选择镜头"></select><label>F <input type="number" id="frame" min="0" max="13016" style="width:85px"></label><button id="go">定位</button><a id="sheet" style="color:#9ce1ef" target="_blank">本秒图版 ↗</a><label>载入正片<input type="file" accept="video/mp4" id="file" style="width:115px"></label></div><video playsinline preload="auto" src="最后一行_最终版_1080p60.mp4"></video><div id="line"></div>
<input type="range" min="0" max="13016" value="0" aria-label="帧号">
<div class="row"><button id="play">播放</button><button id="prev">−1 帧</button><button id="next">+1 帧</button><button id="speed">1×</button><button id="voice">独白　关</button><time></time></div><div class="row" id="marks"></div></section><aside></aside></main>
<footer>空格播放或暂停　·　左右键逐帧　·　点击右侧镜头后可选具体帧号　·　02:16–03:02 含快速闪动和碎镜</footer>
<script>
const beats=BEATS,lines=LINES,$=x=>document.querySelector(x),v=$('video'),slider=$('input[type=range]');
const shots=SHOTS;
for(let r of shots)$('#shots').add(new Option(r.no+'　'+r.name,r.fromFrame));
$('#shots').onchange=e=>jump(+e.target.value);
$('#go').onclick=()=>jump(Math.round(+$('#frame').value));
$('#frame').onkeydown=e=>{if(e.key==='Enter')$('#go').click()};
$('#file').onchange=e=>{if(e.target.files.length)v.src=URL.createObjectURL(e.target.files[0])};
v.onloadedmetadata=()=>jump(+location.hash.slice(1)||n);
let n=0,vo=false,group=-1;
const pad=x=>String(x).padStart(2,'0'),tc=f=>pad(Math.floor(f/3600))+':'+pad(Math.floor(f/60)%60);
function jump(f){v.pause();n=Math.min(13016,Math.max(0,f));v.currentTime=(n+.15)/60;show()}
beats.forEach(([name,f],i)=>{let b=document.createElement('button');b.innerHTML='<b>'+tc(f)+'</b>'+name;b.onclick=()=>jump(f);$('aside').append(b)});
function show(){
 let sec=Math.floor(n/60);
 $('#sheet').href='../逐帧分镜/'+pad(Math.floor(sec/60))+'m'+pad(sec%60)+'s_F'+String(sec*60).padStart(5,'0')+'.jpg';
 if(document.activeElement!==$('#frame'))$('#frame').value=n;
 $('#shots').selectedIndex=shots.findIndex(r=>r.toFrame>n);
 slider.value=n;$('time').textContent=tc(n)+'.'+String(Math.round(n%60*1000/60)).padStart(3,'0')+'  F'+n;
 $('#line').textContent=vo?(lines.find(([a,b])=>a<=n/60&&b>n/60)?.[2]||''):'';
 let i=Math.max(0,beats.findLastIndex(b=>n>=b[1]));
 if(i!==group){group=i;[...$('aside').children].forEach((b,j)=>b.classList.toggle('on',j===i));$('#marks').replaceChildren();for(let f of beats[i].slice(1)){let b=document.createElement('button');b.textContent='F'+f;b.onclick=()=>jump(f);$('#marks').append(b)}}
 for(let b of $('#marks').children)b.classList.toggle('on',b.textContent==='F'+n)
}
function toggle(){if(v.paused)v.play();else v.pause()}
v.onclick=$('#play').onclick=toggle;v.onplay=()=>$('#play').textContent='暂停';v.onpause=()=>$('#play').textContent='播放';
slider.oninput=()=>jump(+slider.value);$('#prev').onclick=()=>jump(n-1);$('#next').onclick=()=>jump(n+1);
$('#voice').onclick=()=>{vo=!vo;$('#voice').textContent='独白　'+(vo?'开':'关');show()};
$('#speed').onclick=()=>{v.playbackRate=v.playbackRate===1?.5:1;$('#speed').textContent=v.playbackRate+'×'};
document.onkeydown=e=>{if(e.target.matches("input[type=number],select"))return;if(['ArrowLeft','ArrowRight','Space'].includes(e.code)){e.preventDefault();if(e.code==='Space')toggle();else jump(n+(e.code==='ArrowLeft'?-1:1))}};
function tick(){if(!v.paused){n=Math.min(13016,Math.floor(v.currentTime*60));show()}requestAnimationFrame(tick)}show();tick()
</script></html>'''.replace('SHOTS',Path('docs/shots.json').read_text()).replace('BEATS',json.dumps(beats,ensure_ascii=False)).replace('LINES',json.dumps(voice,ensure_ascii=False)))

Path('../逐帧分镜').mkdir(exist_ok=True)
from shutil import copyfile
page=Path('../成片/最终版_逐帧分镜.html')
copyfile(page,'../逐帧分镜/逐帧分镜.html')
Path('../逐帧分镜/逐帧分镜.html').write_text(page.read_text().replace('src="最后一行_', 'src="../成片/最后一行_'))
Path('docs/逐帧分镜.html').write_text(page.read_text().replace('src="最后一行_', 'src="../../成片/最后一行_').replace('../逐帧分镜/','../../逐帧分镜/').replace('id="sheet"','id="sheet" hidden'))
