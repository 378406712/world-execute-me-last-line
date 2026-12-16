import json,os,subprocess as sp,html,base64,csv,re
from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
os.chdir(Path(__file__).resolve().parents[1])
D=Path('docs');d=Path('.work/stills');d.mkdir(exist_ok=True,parents=True)
s=json.loads((D/'shots.json').read_text())
chapters=['通电与命名','她能给出的答案','变换与证明','未送达','十二次重试','最后一行']
assert len(s)==89 and s[0]['fromFrame']==0 and s[-1]['toFrame']==13017 and all(a['toFrame']==b['fromFrame'] for a,b in zip(s,s[1:]))
expr='+'.join("eq(n,"+str(r['stillFrame'])+")" for r in s)
sp.run(['ffmpeg','-y','-v','error','-xerror','-i','../成片/最后一行_最终版_1080p60.mp4','-an','-sn','-vf',"select='"+expr+"',scale=960:540:flags=lanczos",'-fps_mode','vfr','-q:v','3','-start_number','0',str(d/'%02d.jpg')],check=True)
def inline(file):return 'data:image/jpeg;base64,'+base64.b64encode(file.read_bytes()).decode()
overview=Image.new('RGB',(2000,18*264),'#0b1020')
draw=ImageDraw.Draw(overview);font=ImageFont.truetype('assets/fonts/mashanzheng-MaShanZheng-Regular.ttf',20)
with (D/'镜头表.csv').open('w',encoding='utf-8-sig') as f,(D/'镜头表.md').open('w') as m:
 w=csv.writer(f,lineterminator='\n');w.writerow('镜号 章节 标题 入点 出点（不含） 起帧 出帧（不含） 帧数 代表帧 景别与运镜 音乐提示 画面与动作 图源 素材路径'.split())
 print('# 最后一行 · 最终版分镜\n\n全片 13,017 帧，帧号从零起算，出点不含该帧。\n\n|镜号|时间|镜头|动作|\n|---|---|---|---|',file=m)
 for i,r in enumerate(s):
  path=d/f'{i:02}.jpg';r['img']=inline(path)
  x=i%5*400+8;y=i//5*264+8
  overview.paste(Image.open(path).resize((384,216)),(x,y))
  draw.text((x,y+221),f"{i:02}  {r['at']}  {r['name']}",font=font,fill='#d7e8ff')
  w.writerow([r['no'],chapters[r['chapter']-1],r['name'],r['at'],r['until'],r['fromFrame'],r['toFrame'],r['toFrame']-r['fromFrame'],r['stillFrame'],r['lens'],r['cue'],r['body'],r['art'],r['path']])
  print(f"|{i:02}|{r['at']} – {r['until']}|{r['name']}|{r['body']}|",file=m)
overview.save(D/'分镜总览.jpg',quality=92)
Image.open(D/'cover.png').resize((960,540)).convert('RGB').save(d/'cover.jpg',quality=90)
def fmt(p):
 p=html.escape(p.strip())
 if p.startswith('## '):return '<h3>'+p[3:]+'</h3>'
 if p.startswith('# '):return '<h2>'+p[2:]+'</h2>'
 if p.startswith(chr(96)*3):return '<pre>'+p[3:-3].strip()+'</pre>'
 return '<p>'+re.sub(chr(96)+'(.+?)'+chr(96),r'<code>\1</code>',p.strip('*'))+'</p>'
story=''.join(map(fmt,(D/'story.md').read_text().split('\n\n')))
t=Path('scripts/handbook.html').read_text()
for a,b in [('渐强终版','最终版'),('12716/60','13017/60'),('3 分 32','3 分 37'),('03:31.933','03:36.950'),('88 镜','89 镜'),('88 SHOTS','89 SHOTS'),('02:11–02:57','02:16–03:02'),('play(+r.no-1,false)','play(+r.no,false)'),('歌词时间索引</a>','原曲时间索引</a>'),('%%STORY%%',story),('%%COVER%%',inline(d/'cover.jpg')),('%%CHAPTERS%%',json.dumps(chapters,ensure_ascii=False)),('%%SHOTS%%',json.dumps(s,ensure_ascii=False))]:t=t.replace(a,b)
(D/'分镜手册.html').write_text(t)
