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
# The first IDR after the moon-lake titles is at source frame 250.
ff('-i',d/'b0.mp4','-map','0:v:0','-c','copy','-f','segment','-segment_frames','250',
   '-reset_timestamps','1',d/'intro%d.mp4')
sp.run(['bash','scripts/lake.sh'],check=True)
split(d/'b8.mp4','offline','4,17')
sp.run(['bash','scripts/fault.sh'],check=True)
cover=d/'cover.png'
sp.run(['sips','-z','1080','1920','docs/cover.png','--out',cover],check=True)
ff('-framerate','60','-i',cover,'-frames:v','1','-vf','scale=out_color_matrix=bt709,format=yuv420p,setsar=1,setparams=color_primaries=bt709:color_trc=bt709:colorspace=bt709',
   '-c:v','libx264','-crf','9','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709',d/'poster.mp4')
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
parts=[('poster',1),('lake',250),('intro1',1370),('keys',180),('b2',1140),('ac',240),('b4',180),('clock',240),('b6',4140),('lead',55),('logo',250),('r2',115),('offline0',240),('fault',780),('offline2',420),('r3',600),('b10',240),('red',240),('b12',2336)]
assert sum(n for _,n in parts)==13017
with (d/'list').open('w') as h:
 for name,n in parts:
  v=probe(d/(name+'.mp4'))[0]
  print(name,v['nb_frames'],flush=True)
  assert int(v['nb_frames'])==n
  print('file',name+'.mp4',file=h);print('duration',stamp(n),file=h)
tmp=d/'master.mp4'
# Shift AAC (including priming) and timed text together. Keep the PNG as cover art too.
ff('-f','concat','-safe','0','-i',d/'list','-itsoffset',stamp(1),'-i',base,'-i',cover,
   '-map','0:v:0','-map','1:a','-map','1:s','-map','2:v:0','-map_metadata','1',
   '-metadata','title=最后一行 · 最终版','-c','copy','-disposition:v:1','attached_pic',
   '-bsf:v:0','setts=pts=PTS:dts=(N-2)*256:duration=256','-movie_timescale','48000','-movflags','+faststart',tmp)
v,a,s,pic=probe(tmp)
assert v['avg_frame_rate']=='60/1' and v['nb_frames']=='13017'
assert pic['disposition']['attached_pic'] and pic['codec_name']=='png'
pts=sp.check_output(['ffprobe','-v','error','-select_streams','v:0','-show_entries','packet=pts','-of','csv=p=0',tmp])
assert sorted(map(int,pts.split()))==list(range(0,13017*256,256))
def packets(path,stream):
 data=sp.check_output(['ffprobe','-v','error','-select_streams',stream,'-show_packets','-show_data_hash','sha256',
                       '-show_entries','packet=pts_time,size,data_hash','-of','json',path])
 # The muxer inserts an empty subtitle sample during the first frame.
 return [p for p in json.loads(data)['packets'] if stream!='s' or int(p['size'])>2]
for stream in ('a','s'):
 before,after=packets(base,stream),packets(tmp,stream)
 assert len(before)==len(after)>0
 for x,y in zip(before,after):
  assert x['data_hash']==y['data_hash']
  assert abs(float(y['pts_time'])-float(x['pts_time'])-1/60)<0.000002
 print(stream,len(after),'packets verified, offset +1 frame',flush=True)
ff('-i',tmp,'-map','0:v:0','-map','0:a','-f','null','-')
tmp.replace(dest)
(dest.parent/'最后一行_封面_1920x1080.png').write_bytes(cover.read_bytes())
print('Full decode passed',dest)
