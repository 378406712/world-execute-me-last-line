 #include "threads.h"
 float keep=alpha,join=ramp(126.23,126.98),leave=ramp(127.57,127.89);
 P hub=mixP(mixP(center,tip-P{235,28},join),tip,leave);
 float tm=t-.68f*max(0.f,t-126.42f);
 float scale=((66+65*sin(3.14*path)+9*hit)*(1-join)+(134+4*hit)*join)*rise*(1-leave);
 P p[16];
 for(int j=0;j<16;j++){
  P a=P{j&1?1:-1,j&2?1:-1}.rot(1.7*tm);
  P b=P{j&4?1:-1,j&8?1:-1}.rot(1.21*tm);
  p[j]=P{a.x,b.x}.rot(.78*tm-.1)*(scale*4/(4+b.y+a.y*.4));
 }
 // Every supporting line of the silhouette bounds the central circle.
 float radius=scale*1.25;
 for(int i=0;i<16;i++)for(int j=i+1;j<16;j++){
  P d=p[j]-p[i];float len=hypot(d.x,d.y);if(len<.01)continue;
  auto cross=[&](P a){return (d.x*a.y-d.y*a.x)/len;};
  float h=cross(p[i]);bool support=true;
  for(P q:p)if((cross(q)-h)*(h>0?1:-1)>.001){support=false;break;}
  if(support)radius=min(radius,abs(h));
 }
 float size=min(180.f*(1-leave),radius*1.46f);
 float draw=ramp(126.37,126.94);
 alpha=keep*(1-leave);
 glow(hub,303,orchid*(.66-.4*draw));
 glow(hub,426,Col(0x170c3a)*(.95*draw));
 for(int j=0;j<16;j++){
  P a=hub+p[j];
  if(!(j%4))quad(a,hub+p[j|1],hub+p[j|3],hub+p[j|2],blue*(.21-.14*draw));
  for(int k:{1,2,4,8})if(!(j&k)){
   P b=hub+p[j|k];
   auto vis=[&](P q){P r=q-hub;return 1-.96*draw*(1-ease((hypot(r.x,r.y)-size*.51)/(size*.20+.01)));};
   for(int l=0;l<32;l++){
    P u=mixP(a,b,l/32.f),w=mixP(a,b,(l+1)/32.f);
    float f=vis(mixP(u,w,.5))*(1-.23*draw);
    line(u,w,6.8,blue*(.36*f));line(u,w,1.85,(k==8?Col(0xffe3b8):white)*f);
   }
   P q=mixP(a,b,frac(beat*.53+(j*4+k)*.38197));
   dot(q,2.5,white*(.86*vis(q)));
  }
  star(a,12+hit*8,white*(1-.97*draw*(1-ease((hypot(p[j].x,p[j].y)-size*.53)/(size*.15+.01)))),t*.2);
 }
 if(draw>0&&size>1){
  glow(hub,size*.95,Col(0x150823)*(.99*draw));
  glow(hub,size*.70,Col(0xe21129)*((.14+.06*hit)*draw));
  for(int pass=0;pass<3;pass++)for(int i=0;i<32;i++){
   float end=32*ramp(126.37+.13*rnd(i+22),126.83+.11*rnd(i+58));
   P a=threads[i][0]*size+hub;
   for(int l=1;l<=32&&l-1<end;l++){
    P b=mixP(threads[i][l-1],threads[i][l],min(1.f,end-l+1))*size+hub;
    line(a,b,(pass==0?11:pass==1?5:1.85)*(1-leave),pass==0?Col(0xff1020)*.105:pass==1?Col(0xff142d)*.36:Col(0xff9a98));
    a=b;
   }
  }
 }
 alpha=keep;
