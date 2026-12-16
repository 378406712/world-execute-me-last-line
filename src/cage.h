 #include "threads.h"
 float keep=alpha,join=ramp(126.24,126.98),leave=ramp(127.57,127.89);
 float tm=t-(t-126.55f)*join,finish=ramp(126.81,127.04);
 P hub=mixP(mixP(center,tip-P{235,28},join),tip,leave);
 float size=(178+9*sin(3.14159*ramp(126.83,127.23))+2*hit)*(1-leave);
 float roll=-.44*(1-join)+.24*(t-127.18)+.51*leave;
 auto place=[&](P q){return hub+q.rot(roll)*size;};
 auto vert=[&](int j){
  P a=P{j&1?1:-1,j&2?1:-1}.rot(1.7*tm);
  P b=P{j&4?1:-1,j&8?1:-1}.rot(1.21*tm);
  float scl=(66+65*sin(3.14*path)+9*hit)*rise*4/(4+b.y+a.y*.4);
  return center+P{a.x,b.x}.rot(.78*tm-.1)*scl;
 };
 alpha=keep*(1-leave);
 glow(center,303,orchid*(.66*(1-join)));
 glow(hub,398,Col(0x130d36)*(.96*join));
 glow(hub,154,Col(0xff2747)*(.13*join));
 if(finish>0&&size>1)
  quad(place({-.5,-.5}),place({.5,-.5}),place({.5,.5}),place({-.5,.5}),white*finish,61);
 int edge=0;
 for(int j=0;j<16;j++){
  P a=vert(j);
  if(!(j%4))quad(a,vert(j|1),vert(j|3),vert(j|2),blue*(.21*(1-join)));
  for(int k:{1,2,4,8})if(!(j&k)){
   P b=vert(j|k);
   int entry=ordering[edge++],idx=abs(entry)-1;
   float u=ramp(126.24+.12*rnd(idx+22),126.84+.14*rnd(idx+58));
   auto point=[&](float s){
    float v=entry<0?32-s:s;
    int h=min(31,int(v));
    P dest=place(mixP(threads[idx][h],threads[idx][h+1],v-h));
    P start=mixP(a,b,s/32.f);
    float arch=4*u*(1-u);
    return hub+(mixP(start,dest,u)-hub).rot(.34*arch);
   };
   P prev=point(0);
   for(int l=1;l<=32;l++){
    P now=point(l),r=(now-hub)*(1.f/max(1.f,size));
    float sweep=exp(-82*pow(r.x+.41*r.y-1.96*(t-127.24),2));
    float gleam=.5+.5*cos(7*r.x-5*r.y+5*(t-127));
    line(prev,now,6.8,blue*(.36*(1-u)));
    line(prev,now,10,Col(0xff1837)*(.078*u));
    line(prev,now,4.2,Col(0xff4152)*(.126*u));
    Col silver=Col(0xc5e3ff);
    silver.r+=.22*gleam;silver.g+=.10*gleam;
    line(prev,now,(1.85+u*(-.59+.47*sweep))*(1-leave), (u<.28?(k==8?Col(0xffe3b8):white):silver)*(1-u*(.26-.21*gleam)));
    prev=now;
   }
   float light=frac(beat*.53+idx*.38197);
   dot(point(light*32),2.5,white*(.86*(1-finish)));
  }
  star(a,(12+hit*8)*(1-join),white*(1-join),t*.2);
 }
 if(join>0&&size>1){
  for(int i=0;i<3;i++){
   float phase=frac((t-126.86)*.39+i/3.f);
   float f=phase*192;
   int l=int(f),j=l/32;
   P q=place(mixP(threads[j][l%32],threads[j][l%32+1],f-l));
   float pulse=.5+.5*cos(10*(t-127)+2.1*i);
   star(q,(4+14*pulse)*(1-leave),white*(finish*(.45+.55*pulse)),roll+.22);
  }
  for(int i=0;i<42;i++){
   float h=sat((t-126.58-.43*rnd(i+80))/.74);
   float a=i*2.39996+.47*h;
   P q=hub+pol(size*(.49+h*(.19+.44*rnd(i+37))),a);
   float w=sin(3.14159*h)*join;
   dot(q,.85+1.4*rnd(i+6),(i%3?white:Col(0xff95ac))*(.81*w));
   if(i%8==0)star(q,7*w,white*(w*.72),a);
  }
 }
 alpha=keep;
