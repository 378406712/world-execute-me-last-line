from pathlib import Path
import numpy as np,subprocess as sp,os
os.chdir(Path(__file__).resolve().parents[1])
def read(f):
 return np.frombuffer(sp.check_output(['ffmpeg','-v','error','-xerror','-i',str(f),'-an','-sn','-vf','scale=128:72:flags=area','-pix_fmt','gray','-f','rawvideo','-']),dtype='uint8').reshape(-1,72,128)
D=Path('../版本档案')
out=read('../成片/最后一行_最终版_1080p60.mp4')
base=read(next((D/'成片').glob('*三图*.mp4'))).copy()
reel=read(next((D/'星格徽记小样').glob('*27秒*.mp4')))
logo=read(next((D/'星丝成徽小样').glob('*.mp4')))
red=read(next((D/'音符渐红小样').glob('*.mp4')))
for n,a in [(1620,reel[:180]),(2940,reel[180:420]),(3360,reel[420:655]),(7795,logo),(8045,reel[905:1020]),(9600,reel[1020:]),(10480,red[70:243])]:
 base[n:n+len(a)]=a
base[:250]=read('.work/final/lake.mp4')
base[8400:9180]=read('.work/final/fault.mp4')
base=np.concatenate((read('.work/final/poster.mp4'),base))
err=np.abs(out.astype('int16')-base).mean((1,2))
print('128x72 luma MAE, frames',len(err),'max',err.max(),'at',err.argmax(),'mean',err.mean(),flush=True)
assert len(err)==13017 and err.max()<2
