// "The last line" — standalone storyboard cut. Times always refer to the full song.
int secondPhoto=25;
const Col amber=0xffce83,orchid=0xd6b7ff,scarlet=0xff304e;
float ramp(float a,float b){return ease((t-a)/(b-a));}
P mixP(P a,P b,float u){return a+(b-a)*u;}
// Work in measured plate coordinates; the camera and object projections share a matrix.
struct Lens{
 P at;float k;
 Lens(int id,float top,float zoom=1,float pivot=.5,bool overlay=false){
  float w=id==28?720:540,h=id==28?405:720;
  k=1920.f/w*zoom;
  at={(1920-w*k)*pivot,-k*top};
  if(overlay)secondPhoto=id;else photo=id;
  rect(at.x,at.y,w*k,h*k,white,overlay?(id==25?32:31):id);
 }
 P operator()(float x,float y){return at+P{x,y}*k;}
 P operator()(P p){return at+p*k;}
};
void leafRain(float start,Col hue,float count=36){
 float age=t-start;
 for(int i=0;i<count;i++){
  float z=rnd(i+941),f=frac(rnd(i+123)+age*(.12+.19*z));
  float x=2260*rnd(i+198)+243*sin(i+f*4.2)-388*f;
  P c{x,f*1380-141};
  float a=i*3.7+f*8;
  P u=pol(6+24*z*z,a),v=u.rot(1.57)*(.38*cos(i*2+f*15));
  quad(c-u,c+v,c+u*.66,c-v*.68,(i%5?hue:white)*(.43+.49*z));
  line(c-u,c+v,.8,white*.46);
 }
}
// Project three inclined hoops and keep the beacons on their tracks.
void armillary(P center,float r,float clock,Col tint,float strength){
 if(r<.1||strength<.001)return;
 float keep=alpha;alpha*=strength;
 for(int j=0;j<3;j++){
  float tilt=j*1.047+clock*.26;
  float h=.19+.13*sin(clock+j),radius=(1+.066*j)*r;
  auto xy=[&](float a){return center+P{radius*cos(a),radius*h*sin(a)}.rot(tilt);};
  for(int i=0;i<110;i++){
   float a=i*tau/110;
   line(xy(a),xy(a+tau/110),i<55?2.2:1.4,tint*(i<55?.91:.52));
   if(i%10==0)dot(xy(a),2.9,white*.92);
  }
  float a=clock*(1+.25*j)+2.094*j;
  for(int i=0;i<26;i++)line(xy(a-i*.021),xy(a-(i+1)*.021),4-i*.1,white*(1-i/26.f));
  star(xy(a),16+23*hit,white);
 }
 arc(center,r*1.18,tint*.42,1.4);
 ticks(center,r*1.18,tint*.88,72,.69,-clock*.27);
 glow(center,r*1.6,tint*.49);
 alpha=keep;
}
// The edge of a turning sheet curls around the binding. Subdivide across the fold
// so the thickness and the staves on the paper survive the turn.
void turnPage(P o,float scale,float f,Col hue){
 if(f<=0||f>=1)return;
 float theta=M_PI*f;
 auto point=[&](float u,float v){
  float a=theta+.47*sin(theta)*sin(u*3.14);
  float x=118*u*cos(a),y=-93*u*sin(a)-17*u-13*sin(3.14*u);
  float depth=sin(theta)*u;
  return o+P{x-v*(22+5*depth),y+v*(9+19*depth)-.21*abs(x)}*(scale/(1-.18*depth));
 };
 float keep=alpha;alpha*=ease(f*8)*(1-ease((f-.83)*5.9));
 for(int j=0;j<48;j++){
  float x=j/48.f,y=(j+1)/48.f;
  quad(point(x,0),point(y,0),point(y,1),point(x,1),Col(0x9e89ca)*(.57+.33*cos(3*x+theta)));
  line(point(x,0),point(y,0),2.7,white);
  line(point(x,1),point(y,1),1.6,hue);
  if(j>3&&j<44)for(int k=1;k<=5;k++)line(point(x,k*.158),point(y,k*.158),1.2,hue*.83);
 }
 line(point(1,0),point(1,1),2.4,white);star(point(1,0),24,white);
 alpha=keep;
}
void library(){
 float a=t-12.736;
 float f=ramp(12.74,15.56);
 Lens cam(24,70+82*f,1.13-.13*f,.39);
 P spine=cam(92,314);
 // A luminous thread unwinds from the last orbit and falls into the book.
 auto thread=[&](float q){return bezier(cam(416,91),cam(76,30),cam(-26,218),spine,q);};
 float u=ramp(12.736,13.721);
 comet(thread,u,.41,amber,5.3);
 star(thread(u),48+18*hit,white,t*.3);
 armillary(thread(u),224*(1-u)+24,a*2,orchid,1-u);
 glow(spine,406,orchid*(.33+.46*hit));
 for(int j=0;j<3;j++)turnPage(spine,cam.k,(t-13.48-.31*j)/.93,amber);
 auto rising=[&](float u){return bezier(spine,spine+P{-387,-494},cam(250,264),cam(348,136),u);};
 float s=ramp(14.29,15.62);
 comet(rising,s,.61,gold,4);star(rising(s),16+17*hit,white);
 if(a>1.9)fountain(cam(348,136),sat((a-2.56)*1.6),282,orchid,55);
 dust(.36);
 rect(686,453,1234,627,ink*.99,16,{1,0},{0,1});
 alpha=(1-ramp(15.40,15.88));
 float rise=ramp(12.74,13.15);
 txt("And let's begin the",{1345,662},1,60,white,.5,0,rise);
 float v=ramp(13.56,13.99);
 txt("SIMULATION",{1345,827},5,115+6*hit,white,.5,1.4,v);
 line({955,876},{955+780*v,876},1.6,amber);star({955+780*v,876},12*v,white);
 txt(caps[idx==9?9:10].zh,{1345,957},4,48,white,.5,8,rise);
 alpha=1;
}
#include "motion.h"
void causeway(){
 bool overlay=t<16.20;
 if(overlay)intro();
 float lift=ramp(15.93,18.38);
 Lens cam(25,380-366*lift,1.065-.065*lift,.64,overlay);
 alpha=ramp(15.70,16.32);
 // Follow the bends of the long bridge, passing in front of every brazier.
 auto rail=[&](float u){
  if(u<.5)return cam(bezier({291,642},{350,444},{267,371},{371,345},u*2));
  if(u<.76)return cam(bezier({371,345},{426,326},{544,318},{434,277},(u-.5)/.26));
  return cam(bezier({434,277},{284,247},{353,230},{409,219},(u-.76)/.24));
 };
 float u=ramp(15.83,18.44);
 for(int i=-1;i<=1;i++){
  auto p=[&](float x){return rail(x)+P{i*26*(1-x),i*8*sin(4*x)};};
  comet(p,u,.31,i?amber:white,i?2:5);
 }
 star(rail(u),43+32*hit,white,.3);
 P lamps[]={{349,453},{365,366},{346,310},{412,341},{444,301},{495,302},{464,270},{392,251},{346,242},{405,223}};
 float when[]={.24,.41,.48,.57,.61,.70,.74,.81,.87,.96};
 for(int j=0;j<10;j++){
  float w=ease((u-when[j])*32),b=exp(-abs(u-when[j]-.03)*32);
  P p=cam(lamps[j]);glow(p,145,amber*(w*.63+b*.7));star(p,w*(13+37*b+10*hit),white);
 }
 P door=cam(409,174);
 float open=ramp(17.85,19.34);
 armillary(door,open*124,t*2,gold,open);
 glow(cam(408,220),540,amber*(.33*open+.57*ramp(19.1,19.56)));
 alpha=1;dust(.36,gold);
 callTitle();
}
void sanctuary(bool night){
 float age=t-(night?121.558:84.908);
 float tilt=night?ramp(121.86,124.48):ramp(85.04,87.52);
 Lens cam(night?27:26,(night?211:226)*(1-tilt),1.066-.066*tilt,.61);
 float flow=night?ramp(121.56,124.26):ramp(84.91,87.1);
 float y=night?280:306;
 for(int j=0;j<=30;j++){
  float u=j/30.f,h=287*u*u;
  float delta=night?flow-u:flow-1+u;
  float wave=exp(-abs(delta)*19);
  float w=29+h*.42;
  P a=cam(388-w,y+h),b=cam(388+w,y+h);
  Col tint=night?scarlet:orchid;
  line(a,b,2+3*wave,tint*(wave*.89));
  P p=mixP(a,b,night?.5+.5*cos(28*delta):.5+.5*sin(28*delta));
  if(wave>.08){glow(p,107,tint*wave);star(p,32*wave,white);}
 }
 if(!night){
  float g=ramp(85.90,87.48);
  P throne=cam(383,301),starAt=cam(379,76);
  P bead=mixP(throne,starAt,g);
  line(throne,bead,2,amber);
  glow(bead,265,orchid*.7);star(bead,60+56*hit,white,t*.36);
  armillary(starAt,132+138*g,t*1.81,amber,ramp(86.61,87.45));
  for(int j=0;j<3;j++){
   float r=frac(.67*age+j/3.f);
   arc(throne,57+315*r,orchid*((1-r)*.76),2.5,0,tau,.16);
  }
  if(t>=87.48)fountain(starAt,sat((t-87.48)*1.06),809,amber,165);
  leafRain(84.91,0xf07cbe,33);
 }else{
  P moon=cam(163,34),core=cam(391,239);
  float up=ramp(123.44,124.83);
  auto arcBack=[&](float u){return bezier(core,cam(325,201),cam(394,14),moon,u);};
  if(up>0){comet(arcBack,up,.43,scarlet,5);star(arcBack(up),34,white);}
  armillary(core,117-55*up,t*-1.74,orchid,1-.66*up);
  arc(moon,226,scarlet*.88,2.1,.13,tau*up);
  glow(moon,430,scarlet*(.33*up));
  // Missing blocks from memory.clear are drawn out of the architecture.
  for(int i=0;i<112;i++){
   float q=frac(age*.42+rnd(i));
   P pos=mixP(cam(355+rnd(i+915)*75,287+rnd(i+49)*120),moon,q)+P{sin(q*6+i)*130,cos(q*5+i)*60}*sin(q*3.14);
   float w=(3+21*rnd(i+2))*sin(q*3.14);
   box(pos.x,pos.y,w,w,(i%5?scarlet:white)*(.46*flow),1.7);
  }
  leafRain(121.55,scarlet);
 }
 dust(.36,white);
 if(t<125.36)caption();
}
void verdict(){
 bool overlap=t<125.80;
 if(overlap)sanctuary(true);
 float rise=ramp(125.50,126.31),down=ramp(127.06,127.72),send=ramp(127.72,128.38);
 float fall=ramp(127.98,129.06);
 float z=1+.052*rise+.26*fall;
 // Tilt down from the raised index to the other fingertip.
 float tiltDown=ramp(127.68,128.42);
 Lens cam(28,(1-1/z)*(115+288*fall)+78*tiltDown/z,z,.50,overlap);
 rect(0,604,1920,276,ink*tiltDown,8);
 rect(0,880,1920,200,ink*tiltDown);
 rect(0,0,1480,681,ink*(.95*fall),16,{0,1},{1,0});
 P gate=cam(294,140),tip=cam(391,156),low=cam(369,365);
 alpha=ramp(125.45,125.89);
 auto orbit=[&](float s){return bezier(gate,cam(204,240),cam(348,279),tip,s);};
 float path=ramp(125.78,127.08);
 P center=orbit(path);comet(orbit,path,.42,gold,4);
 // Perspective projection of a hypercube; 16 vertices collapse into one staff.
 float keep=alpha;
 alpha*=1-ramp(127.58,127.99);
 auto vert=[&](int j){
  P a=P{j&1?1:-1,j&2?1:-1}.rot(1.7*t);
  P b=P{j&4?1:-1,j&8?1:-1}.rot(1.21*t);
  float scl=(66+65*sin(3.14*path)+9*hit)*rise*4/(4+b.y+a.y*.4);
  P r=P{a.x,b.x}.rot(.78*t)*scl;
  return center+P{r.x*(1+2*down),r.y*(1-down)}.rot(-.1);
 };
 glow(center,303,orchid*.72);
 for(int j=0;j<16;j++){
  P pos=vert(j);
  if(!(j%4))quad(pos,vert(j|1),vert(j|3),vert(j|2),blue*.21);
  for(int k:{1,2,4,8})if(!(j&k)){
   P end=vert(j|k);line(pos,end,7,blue*.51);line(pos,end,2.1,k==8?gold:white);
   dot(mixP(pos,end,frac(beat*.89+j*.45)),3.7,white);
  }
  star(pos,12+hit*8,white,t*.2);
 }
 alpha=keep;
 if(down>0){
  float b=sat((t-127.06)/.88);
  arc(tip,1160*b,white*(1-b),4.6,0,tau,.38,-.1);
  fountain(tip,b,853,orchid,180);
  auto hand=[&](float u){return bezier(tip,cam(516,211),cam(277,214),low,u);};
  comet(hand,send,.42,scarlet,6);
  star(hand(send),36+24*hit,white);
  if(send>.55){
   for(int i=0;i<4;i++){
    float a=frac((t-128.10)*.91+i*.25);
    arc(low,33+621*a,scarlet*((1-a)*send),3.3,0,tau,.19,-.045);
   }
   glow(low,202,scarlet*.86);star(low,34+34*hit,white);
  }
 }
 alpha=1;
 if(t>128.34){
  float k=ramp(128.34,129.01);alpha=k;
  rect(0,0,1386,1080,ink*.97,10);
  P o{138,499},anchor{o.x+616,o.y+34};
  auto brake=[&](float v){return bezier(low,low+P{-75,-230},anchor+P{189,124},anchor,v);};
  comet(brake,k,.64,scarlet,3.6);
  txt("07  /  RECONNECT",o-P{0,107},0,22,orchid,0,4);
  txt("you.online = true",o,0,59,white,0,0,k);
  float no=ramp(129.06,129.57);
  line(anchor,anchor-P{616*no,0},4,scarlet);
  star(anchor-P{616*no,0},18*no,white);
  txt("READ ONLY",o+P{0,110},0,38,scarlet,0,5,no);
  alpha=1;
 }
 caption(t<128.42?935:917);
}
void dragon(bool recall){
 float a=t-(recall?169.654:161.414);
 float lower=recall?1:ramp(162.46,164.29);
 float zoom=recall?1.20-.20*ramp(169.654,172.40):1.12-.12*lower;
 Lens cam(30,63+222*lower+(recall?39*(1-ramp(169.65,172.53)):0),zoom,.23);
 P eye=cam(172,214),gem=cam(271,350);
 if(!recall){
  auto tears=[&](float u){return bezier(eye,cam(104,236),cam(295,344),cam(98,428),u);};
  float u=ramp(162.11,164.08);
  glow(eye,150,red*(.47+hit*.35));star(eye,18+hit*16,white,-.39);
  if(u>0&&u<1){
   comet(tears,u,.21,scarlet,4);star(tears(u),23+22*hit,white);
  }
  if(t<162.462){
   float w=1-ramp(161.79,162.43);
   rect(0,521,1920,559,ink*.92,8);
   S word="EXECUTION";float x=960-width(word,2,251,4)*.5;
   for(int j=0;j<9;j++){
    S l=word.substr(j,1);float iw=width(l,2,251);
    P c=mixP({x+iw*.5,883},eye,(1-w));
    c.y-=sin(w*3.14)*rnd(j)*529;
    txt(l,c,2,251*(.2+.8*w),white*w,.5,0,1,(1-w)*(j-4));
    x+=iw+4;
   }
   glitch=.18*hit;return;
  }
 }
 // The two fingers reach separate parts of the same keyboard.
 float k=(t-.174)*130/30;
 auto key=[&](int j){
  int seq[]={0,3,1,4,2,1,3,4};
  int n=seq[j%8];
  P p[]={cam(65,476),cam(76,465),cam(108,430),cam(112,421),cam(132,407)};
  return p[n];
 };
 if(recall){
 // The colour travels out from the hands while the melody returns to them.
 auto mixColor=[](Col a,Col b,float f){
  a.r+=(b.r-a.r)*f;a.g+=(b.g-a.g)*f;a.b+=(b.b-a.b)*f;return a;
 };
 auto dye=[&](float u){return ease((t-171.13f-.82f*u)/.40f);};
 auto crack=[&](float u){return ease((t-171.70f-.48f*u)/.35f);};
 auto tint=[&](Col base,Col end,float x){
  return mixColor(mixColor(base,0xffb6b2,ease(x*1.72)),end,ease((x-.32)/.68));
 };
 auto inkNote=[&](P h,float size,float ang,bool pair,int seed,float u,float fade){
  float x=dye(u),d=crack(u);
  Col c=tint(white,seed%2?0xff384f:0xff7986,x);
  alpha=fade;
  glow(h,73*size,Col(0xff5266)*(1.55*x*(1-x)+.15*x));
  note(h,size,ang,c*(1-ease(d*1.5)),pair);
  alpha=fade*ease(d*1.65);
  if(d>0)dissonance(h,size,ang,c,pair,d,seed);
  alpha=1;
 };
 auto track=[&](float u,float n){
  return bezier(cam(110,433),cam(230,232),cam(417,466),cam(570,302),u)
    +P{0,n*(11+22*u)+8*sin(11*u-t*5)+crack(u)*6*sin(u*66+n+t*7)};
 };
 for(int n=-2;n<=2;n++){
  P p=track(0,n);
  for(int j=1;j<=260;j++){
   float u=j/260.f,x=dye(u+n*.009),d=crack(u);
   P next=track(u,n);
   float gap=abs(frac(6.4*u+n*.21+t*.3+.45)-.5);
   float visibility=1-d*(1-ease((gap-.043*d)/.02));
   Col shade=tint(0xffdaac,scarlet,x);
   line(p,next,1.7,shade*(.79*visibility));
   float crest=4*x*(1-x);
   if(crest>.01)line(p,next,4,Col(0xffbdb2)*(.17*crest*crest));
   p=next;
  }
 }
 for(int j=0;j<9;j++){
  float u=frac((j-beat)/9.f),pitch=round(5*rnd(718+j))-2;
  P h=track(u,pitch),v=track(u+.005,pitch)-track(u-.005,pitch);
  inkNote(h,1.12+.62*u+.13*spec[9+j],atan2(v.y,v.x),j%3==2,34+j,u,ease(u/.07));
 }
 for(int j=0;j<4;j++){
  float f=frac(k)+j;P origin=key(int(k)-j);
  P dir=pol(8,-.99),cross=pol(59,-.13);
  float flash=exp(-f*2.55);
  Col shade=tint(0xffdaac,scarlet,dye(-.08));
  quad(origin-dir-cross,origin+dir-cross,origin+dir+cross,origin-dir+cross,shade*(.8*flash));
  glow(origin,202,shade*flash);
  arc(origin,16+91*f,shade*max(0.f,1-f),2.5,0,tau,.32,-.1);
  if(j==0)star(origin,41+72*flash,white*(1-.67*f),-.12);
  if(j<3){
   int id=int(k)-j;
   float born=.174f+id*30.f/130;
   bool out=born>=171.46;
   float q=out?f/3:1-f/3;
   P end=track(.18,0);
   P p=bezier(origin,origin+P{112,-171},end+P{-125,81},end,q);
   inkNote(p,1,-.31,id%3==0,id,.18*q,ease(f/.48)*ease((3-f)/.6));
  }
 }
 float burst=ramp(171.94,172.55);
 if(burst>0){alpha=ease(burst*4);fountain(track(.57,0),burst,823,scarlet,84);}
 alpha=1;leafRain(161.41,scarlet,24);caption();return;
 }
 float strength=recall?1:ramp(162.91,163.88);
 float snap=recall?ramp(171.698,172.54):1;
 Col shade=recall&&snap<.46?Col(0xffdaac):scarlet;
 // A stave winds out of the played keys. During "have you back" each note
 // returns to its key; at "run" the reassembled stave snaps.
 auto band=[&](float u,float n){
  P pt=bezier(cam(110,433),cam(230,232),cam(417,466),cam(570,302),u);
  return pt+P{0,n*(11+22*u)+8*sin(11*u-t*5)+snap*6*sin(u*66+n+t*7)};
 };
 alpha=strength;
 for(int n=-2;n<=2;n++){
  P p=band(0,n);
  for(int j=1;j<=160;j++){
   float u=j/160.f;P next=band(u,n);
   if(frac(6.4*u+n*.21+t*.3)>.105*snap)line(p,next,1.7,shade*.79);
   p=next;
  }
 }
 for(int j=0;j<9;j++){
  float u=frac((j+beat*(recall?-1:1))/9.f);
  float pitch=round(5*rnd(718+j))-2;
  P h=band(u,pitch);
  float angle=atan2((band(u+.01,pitch)-h).y,(band(u+.01,pitch)-h).x);
  float scale=1.12+.62*u+.13*spec[9+j];
  float fracture=recall?snap:ease((u-.06)*2.6);
  if(fracture>.08)dissonance(h,scale,angle,j%2?scarlet:Col(0xff8899),j%3==2,fracture,34+j);
  else note(h,scale,angle,white,j%3==2);
 }
 for(int j=0;j<4;j++){
  float f=frac(k)+j;
  P origin=key(int(k)-j);
  P dir=pol(8,-.99),cross=pol(59,-.13);
  float flash=exp(-f*2.55);
  quad(origin-dir-cross,origin+dir-cross,origin+dir+cross,origin-dir+cross,shade*(.8*flash));
  glow(origin,202,shade*flash);
  arc(origin,16+91*f,shade*max(0.f,1-f),2.5,0,tau,.32,-.1);
  if(j==0)star(origin,41+72*flash,white*(1-.67*f),-.12);
  if(j<3){
   float q=recall&&snap<.1?1-f/3:f/3;
   P p=bezier(origin,origin+P{112,-171},band(.18,0)+P{-125,81},band(.18,0),q);
   if(snap>.24)dissonance(p,1.04,-.31,scarlet,j==1,q,int(k)-j);
   else note(p,1,-.31,white,j==1);
  }
 }
 if(recall&&snap>0)fountain(band(.57,0),snap,823,scarlet,204);
 alpha=1;
 leafRain(161.41,scarlet,24);
 caption();
}
void lastLine(){
 float a=t-194.786,b=ramp(194.79,198.84);
 Lens cam(29,133-43*b,1.13-.13*b,.41);
 P root=cam(92,314);
 float phase=ramp(194.78,195.16);
 rect(607,0,1313,1080,ink*.99,9);glow({1487,596},826,ink*.95);
 glow(root,440,amber*.55);
 turnPage(root,cam.k,(a-.06)/.83,amber);
 // Return the exact line that was denied on the stairs.
 float start=1024,baseline=596;
 S old="you.online = true",code="you.setFree();";
 // Erase on the bass attack, then reserve one final beat just for the semicolon.
 float erase=ramp(195.42,195.91),typed=sat((t-196.15)/.85);
 bool writing=t>=196.1;
 bool sealed=t>=197.265;
 int count=sealed?int(code.size()):int(typed*(code.size()-1));
 S text=writing?code.substr(0,count):old.substr(0,round(old.size()*(1-erase)));
 alpha=phase;
 float away=1-ramp(198.03,198.50);
 txt("一路向北 / GPT-6.3-Astra",{start,356},0,26,amber,0,2,phase);
 txt("最后一行，留给你。",{start,467},4,54,white,0,2,ramp(194.97,195.68));
 txt(sealed?text.substr(0,text.size()-1):text,{start,baseline},0,64,(writing?white:Col(0xffb9ca))*away,0,1);
 if(sealed){
  P mark{start+width(text.substr(0,text.size()-1),0,64,1)+1,baseline};
  float flash=exp(-(t-197.265)*9);
  glow(mark+P{19,-16},82,amber*(.85*flash));
  txt(";",mark,0,64,gold*away,0);
  star(mark+P{20,-45},16*flash,white);
 }
 P pen{start+(text.size()?width(text,0,64,1):0)+4,baseline-25};
 if(!sealed)line(pen-P{0,37},pen+P{0,35},3,writing?gold:scarlet);
 float ex=width(old,0,64,1);
 line({start,633},{start+ex,633},1.6,orchid*.66);
 if(!writing)line({start,577},{start+ex*ramp(195.28,195.5),577},2.7,scarlet*(1-erase));
 auto stream=[&](float u){return bezier(root,cam(195,142),P{661,821},P{start,633},u);};
 float path=ramp(195.50,196.16);
 comet(stream,path,.48,amber,4);
 star(stream(path),23+hit*17,white);
 for(int j=0;j<140;j++){
  float f=sat((a-.68-rnd(j)*.47)*1.23);
  P p{start+ex*(1-f*.64)*rnd(j+500),578};
  P h=bezier(p,p+P{-151,202},{896,841},root,f);
  float w=(1+7*rnd(j+41))*sin(3.14159*f);
  rect(h.x,h.y,w,w,j%3?scarlet:white);
 }
 if(t>=197.50){
  float fly=ramp(197.56,198.99);
  auto path=[&](float q){return bezier(pen,{1913,164},{843,398},{590,-188},q);};
  comet(path,fly,.49,amber,5);
  alpha=ramp(197.5,197.73);
  paper(path(fly),45+97*fly,.33+fly*.33,t*9,1,amber,true);
  fountain(pen,sat(fly*2.32),505,amber,89);
 }
 alpha=1;dust(.21,white,.49);
 opacity=1-ramp(198.38,199.136);
}
#include "shards.h"
void board(){
 if(t>=14.94&&t<15.83){intro();return;}
 if(t>=7.276&&t<9.921){parameters();return;}
 if(idx>=24&&idx<30){signalCut();return;}
 if(idx>=56&&idx<62){identityCut();return;}

 if(t>=12.736&&t<15.62)library();
 else if(t>=15.62&&t<19.56){
 causeway();
 float a=t-14.94;
 glitch=(.48*exp(-a*5)+.18*hit)*(1-ramp(16.47,16.78));
}
 else if(t>=84.908&&t<88.417)sanctuary(false);
 else if(t>=121.558&&t<125.36)sanctuary(true);
 else if(t>=125.36&&t<131.054)verdict();
 else if(t>=161.414&&t<164.996)dragon(false);
 else if(t>=169.654&&t<172.542)dragon(true);
 else if(t>=194.786&&t<199.136)lastLine();
 else compose();
 if(t>=155&&t<158.73){
  for(float q:{155.26f,155.72f,156.19f,156.655f,157.115f,157.58f,158.035f,158.495f})glass(q,{1062,294},false);
 }
 if(t>=161.41&&t<163.4){
  for(float q:{161.86f,162.145f,162.425f,162.65f})glass(q,{632,601},true);
 }
}
