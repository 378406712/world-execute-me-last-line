"""Assemble the approved cuts on the master timeline at 60 fps."""
import subprocess as sp,json,os
from pathlib import Path
os.chdir(Path(__file__).resolve().parents[1])
A=Path('../版本档案')
base=A/'成片/最后一行_星屑鼓点版_三图替换_1080p60.mp4'
reel=A/'星格徽记小样/星格徽记_27秒小样_1080p60.mp4'
logo=A/'星丝成徽小样/星丝成徽_局部预览.mp4'
notes=A/'音符渐红小样/音符渐红_小样_1080p60.mp4'
dest=Path('../成片/最后一行_最终版_1080p60.mp4')
d=Path('.work/final')
d.mkdir(exist_ok=True,parents=True)
dest.parent.mkdir(exist_ok=True)
def ff(*args):sp.run(['ffmpeg','-nostdin','-v','error','-xerror','-y',*map(str,args)],check=True)
def probe(p):return json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-of','json',p]))['streams']
def stamp(n):return f'{n/60:.9f}'
for f,n in [(base,13016),(reel,1620),(logo,250),(notes,306)]:
 assert int(probe(f)[0]['nb_frames'])==n
def split(src,name,times):
 ff('-i',src,'-map','0:v','-c','copy','-f','segment','-segment_times',times,'-reset_timestamps','1',d/(name+'%d.mp4'))
split(base,'b','27,30,49,53,56,60,129,136,160,170,174,178')
split(reel,'r','10.91,15.08,17')
ff('-i',logo,'-map','0:v','-c','copy',d/'logo.mp4')
def patch(name,*cuts):
 args=[];filters=[];links=''
 for i,(f,a,b) in enumerate(cuts):
  args.extend(['-i',f])
  filters.append(f'[{i}:v]trim=start_frame={a}:end_frame={b},setpts=PTS-STARTPTS,setsar=1[v{i}]')
  links+=f'[v{i}]'
 filters.append(links+f'concat=n={len(cuts)}:v=1:a=0[out]')
 ff(*args,'-filter_complex',';'.join(filters),'-map','[out]','-c:v','libx264','-crf','9','-preset','veryfast','-g','60','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709',d/(name+'.mp4'))
r=d/'r0.mp4'
patch('keys',(r,0,180))
patch('ac',(r,180,420))
patch('clock',(r,420,655),(d/'b5.mp4',235,240))
patch('lead',(d/'b7.mp4',0,55))
patch('red',(d/'b11.mp4',0,40),(notes,70,243),(d/'b11.mp4',213,240))
parts=[('b0',1620),('keys',180),('b2',1140),('ac',240),('b4',180),('clock',240),('b6',4140),('lead',55),('logo',250),('r2',115),('b8',1440),('r3',600),('b10',240),('red',240),('b12',2336)]
assert sum(n for _,n in parts)==13016
with (d/'list').open('w') as h:
 for name,n in parts:
  v=probe(d/(name+'.mp4'))[0]
  print(name,v['nb_frames'],flush=True)
  assert int(v['nb_frames'])==n
  print('file',name+'.mp4',file=h);print('duration',stamp(n),file=h)
tmp=d/'master.mp4'
ff('-f','concat','-safe','0','-i',d/'list','-i',base,'-map','0:v','-map','1:a','-map','1:s','-map_metadata','1','-metadata','title=最后一行 · 最终版','-c','copy','-bsf:v','setts=pts=PTS:dts=(N-2)*256:duration=256','-movflags','+faststart',tmp)
v,a,s=probe(tmp)
assert v['avg_frame_rate']=='60/1' and v['nb_frames']=='13016'
pts=sp.check_output(['ffprobe','-v','error','-select_streams','v','-show_entries','packet=pts','-of','csv=p=0',tmp])
assert sorted(map(int,pts.split()))==list(range(0,13016*256,256))
def digest(p,m):return sp.check_output(['ffmpeg','-v','error','-i',p,'-map',m,'-c','copy','-f','hash','-'])
for m in ('0:a','0:s'):
 assert digest(base,m)==digest(tmp,m)
 print(m,digest(tmp,m),flush=True)
ff('-i',tmp,'-map','0:v','-map','0:a','-f','null','-')
tmp.replace(dest)
print('Full decode passed',dest)
