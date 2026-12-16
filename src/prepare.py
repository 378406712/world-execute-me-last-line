from PIL import ImageFont,ImageDraw,Image
from pathlib import Path
import subprocess, json,numpy as np
D=Path('src')
W=Path('.work')
W.mkdir(exist_ok=True)
subprocess.run(['sips','-s','format','png','-Z','512','assets/image/openai-mark.svg','--out','.work/logo.png'],check=True)
words=(Path('../本地素材/lyrics/world-execute-me.en-zh.txt')).read_text().splitlines()
timing=json.loads((D/'timing.json').read_text())['lines']
assert len(words)==len(timing)==129 and all(w.count("|")==1 for w in words)
with (W/'tracks').open('w') as out:
 for t,w in zip(timing,words):
  print(max(t['start']-.17,0),t['end']-.17,int(t['emphasis']),w,sep='|',file=out)
data=subprocess.check_output('ffmpeg -loglevel error -i ../本地素材/audio/mili-world-execute-me.m4a -ar 16000 -ac 1 -f s16le -'.split())
audio=np.frombuffer(data,dtype='<i2').astype(float)
F=np.fft.rfftfreq(1024,1/16000)
H=np.hanning(1024)
freq=np.geomspace(40,7800,49)
M=np.zeros((513,48))
for i in range(48):
 M[(F>=freq[i])&(F<freq[i+1]),i]=1
 if not M[:,i].any():M[np.argmin(abs(F-freq[i])),i]=1
A=np.zeros((12720,48))
audio=np.pad(audio,(512,5000))
for j in range(0,len(A),120):
 k=(np.arange(j,j+120)*16000/60).astype(int)
 A[j:j+120]=abs(np.fft.rfft(audio[k[:,None]+np.arange(1024)]*H))@M
A=np.clip((A/np.percentile(A,98,axis=0))**.58,0,1.3)
for j in range(1,len(A)):A[j]=.35*A[j]+.65*A[j-1]
A.astype('f').tofile(W/'spec')
atlas=Image.new('L',(4096,4096))
draw=ImageDraw.Draw(atlas)
chars=''.join(sorted(set(c for c in (Path('../本地素材/lyrics/world-execute-me.en-zh.txt')).read_text()+''.join(p.read_text() for p in D.glob('*.h')) if ord(c)>127)))
with open(W/'metrics','w') as fp:
 y=x=row=0
 for typ,(name,idx,sz) in enumerate([('Menlo.ttc',0,64),('Supplemental/Apple Chancery.ttf',0,158),('Avenir Next Condensed.ttc',9,180),('Supplemental/Didot.ttc',0,180),('Supplemental/Songti.ttc',1,76),('assets/fonts/cinzeldecorative-CinzelDecorative-Bold.ttf',0,141),('Supplemental/Iowan Old Style.ttc',5,148),('assets/fonts/mashanzheng-MaShanZheng-Regular.ttf',0,88),('Supplemental/Cochin.ttc',2,134)]):
  font=ImageFont.truetype(name if name.startswith('assets/') else '/System/Library/Fonts/'+name,sz,index=idx)
  for c in ([u for u in chars if (ord(u)>=0x3000)==(typ==7)] if typ in (4,7) else ''.join(map(chr,range(32,127)))):
   l,t,r,b=font.getbbox(c,anchor='ls')
   w,h=r-l+8,b-t+8
   if x+w>=4096: y+=row+4;row=x=0
   draw.text((x-l+4,y-t+4),c,font=font,fill=255,anchor='ls')
   print(typ,ord(c),x,y,w,h,l-4,t-4,font.getlength(c),sz,file=fp)
   x+=w+4;row=max(row,h)
 print('atlas',y+row)
 assert y+row<4050
atlas.paste(255,(0,4080,10,4096))
(W/'atlas').write_bytes(atlas.tobytes())

# Preserve the joins in each hand-lettered run.
from PIL import ImageFont, ImageDraw, Image
a=Image.frombytes('L',(4096,4096),Path('.work/atlas').read_bytes())
assert not a.crop((2000,3800,4096,4096)).getbbox()
draw=ImageDraw.Draw(a)
x=2004
with (W/'metrics').open('a') as out:

 for i,(word,weight) in enumerate([('world.',1),('execute',2),('(me)',1),(';',2)]):
  f=ImageFont.truetype('/System/Library/Fonts/Supplemental/SnellRoundhand.ttc',216,index=weight)
  l,y,r,b=f.getbbox(word,anchor='ls')
  w,h=r-l+10,b-y+10
  assert x+w<4096 and h<288
  draw.text((x+5-l,3810-y),word,font=f,fill=255,anchor='ls')
  print(9,65+i,x,3805,w,h,l-5,y-5,f.getlength(word),216,file=out)
  x+=w+6
(W/'atlas').write_bytes(a.tobytes())
