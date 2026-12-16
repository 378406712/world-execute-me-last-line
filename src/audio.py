import subprocess as sp,numpy as np
pcm=np.frombuffer(sp.check_output('ffmpeg -loglevel error -i ../本地素材/audio/mili-world-execute-me.m4a -ac 1 -ar 24000 -f f32le -'.split()),dtype='<f4')
x=np.pad(pcm,(768,2400))
def band(N,start,end):
 a=np.lib.stride_tricks.sliding_window_view(x[768-N//2:],N)[::120]
 s=np.abs(np.fft.rfft(a*np.hanning(N),axis=1)[:,int(start*N/24000):int(end*N/24000)])
 power=np.linalg.norm(s,axis=1)
 flux=np.linalg.norm(np.maximum(0,s-np.roll(s,4,axis=0)),axis=1)
 v=flux*.72/np.percentile(flux,99.5)+power*.28/np.percentile(power,99.5)
 return v[:42390]
data=np.stack([band(1536,35,160),band(768,250,2300),band(480,4500,11200)],axis=1)
out=np.zeros((12716,4))
for i in range(1,len(out)):
 k=round(i*200/60)
 v=data[k-2:k+2].max(axis=0)
 out[i,:3]=np.maximum(out[i-1,:3]*[.78,.86,.7],np.clip((v-[.22,.23,.20])/[.75,.72,.64],0,1))
 out[i,3]=np.maximum(out[i-1,3]*.57,np.clip((v[0]-.4)*1.55,0,1))
out.astype('<f4').tofile('.work/beat')
