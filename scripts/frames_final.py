from pathlib import Path
import subprocess as sp,csv,os,json
from PIL import Image, ImageFont, ImageDraw
os.chdir(Path(__file__).resolve().parents[1])
D=Path('../逐帧分镜')
D.mkdir(exist_ok=True)
v='../成片/最后一行_最终版_1080p60.mp4'
F=ImageFont.truetype('/System/Library/Fonts/Menlo.ttc',14)
rows=json.loads(Path('docs/shots.json').read_text())
p=sp.Popen(['ffmpeg','-v','error','-xerror','-i',v,'-an','-sn','-vf','scale=320:180:flags=area','-pix_fmt','rgb24','-f','rawvideo','-'],stdout=sp.PIPE)
with (D/'全帧索引.csv').open('w',encoding='utf-8-sig') as f:
 w=csv.writer(f);w.writerow(['帧号','时码 60fps','镜号','镜名','图版','行','列'])
 k=0
 for n in range(13017):
  if n==rows[k]['toFrame']:k+=1
  r=rows[k]
  sec,j=divmod(n,60);y,x=divmod(j,6)
  file=f'{sec//60:02}m{sec%60:02}s_F{sec*60:05}.jpg'
  tc=f'{sec//60:02}:{sec%60:02}:{j:02}'
  if not j:
   tile=Image.new('RGB',(1968,2080),'#0b1021');draw=ImageDraw.Draw(tile)
  frame=Image.frombytes('RGB',(320,180),p.stdout.read(320*180*3))
  tile.paste(frame,(328*x+4,208*y+4))
  draw.text((328*x+8,208*y+187),f'F{n:05}    {tc}    SHOT {k:02}',font=F,fill='#b5e8ff' if n!=r['fromFrame'] else '#ffd798')
  w.writerow([n,tc,r['no'],r['name'],file,y+1,x+1])
  if j==59 or n==13016:tile.save(D/file,quality=90)
assert not p.stdout.read() and p.wait()==0
print('13017 frames, 217 sheets')
