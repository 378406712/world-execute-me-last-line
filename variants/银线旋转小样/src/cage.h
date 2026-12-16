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
 float size=min(148.f*(1-leave),radius*1.24f);
 float draw=ramp(126.19,126.71);
 alpha=keep*(1-leave);
 glow(hub,303,orchid*(.66-.4*draw));
 glow(hub,426,Col(0x170c3a)*(.95*draw));
 for(int j=0;j<16;j++){
  P a=hub+p[j];
  if(!(j%4))quad(a,hub+p[j|1],hub+p[j|3],hub+p[j|2],blue*(.21-.14*draw));
  for(int k:{1,2,4,8})if(!(j&k)){
   P b=hub+p[j|k];
   auto vis=[&](P q){P r=q-hub;return 1-.82*draw*(1-ease((hypot(r.x,r.y)-size*.44)/(size*.32+.01)));};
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
  float yaw=1.81*(t-126.99),roll=.78*(tm-126.6)+.57*(t-127.0);
  float pitch=.25*sin(2.9*(t-126.78));
  auto project=[&](P uv,float &depth){
   float x=uv.x*cos(yaw),z=-uv.x*sin(yaw);
   float y=uv.y*cos(pitch)-z*sin(pitch);
   depth=z*cos(pitch)+uv.y*sin(pitch);
   return hub+P{x,y}.rot(roll)*(size/(1-.34*depth));
  };
  glow(hub,size*1.15,Col(0x161333)*(.57*draw));
  glow(hub,size*.79,Col(0xff2036)*(.075*draw));
  for(int pass=0;pass<3;pass++)for(int i=0;i<32;i++){
   float z;
   P a=project(threads[i][0],z);
   for(int l=1;l<=32;l++){
    P b=project(threads[i][l],z);
    float shine=.5+.5*cos(5*(t-126.6)+threads[i][l].x*4+threads[i][l].y*2);
    float weight=draw*(.80+.12*shine+.35*z);
    Col c=pass==0?Col(0xff1732)*.064:pass==1?Col(0xff3444)*.155:Col(0xc5e4ff);
    line(a,b,(pass==0?10:pass==1?4.7:1.28)*(1-leave),c*weight);
    a=b;
   }
  }
 }
 alpha=keep;
