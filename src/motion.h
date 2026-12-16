// Time-driven interaction paths. Re-evaluate the same paths for the trailing edge.
float smooth(float x,float a,float b){return ease((x-a)/(b-a));}
template<class Track>void pointer(Track path,float f,float press,Col col,float size=1.1){
 P p=path(f),last=p;
 for(int j=1;j<25;j++){
  float q=j/25.f;
  P pt=path(max(0.f,f-q*.061f));
  line(last,pt,5*(1-q),col*(.72*(1-q)));last=pt;
 }
 float d=(f-press)*8;
 if(d>=0&&d<=1){
  arc(path(press),12+69*d,col*(1-d),3);
  for(int i=0;i<9;i++)dot(path(press)+pol(21+65*d,i*tau/9),3.4,white*(1-d));
 }
 float scale=size*(1-.26*exp(-pow((f-press)*70,2)));
 cursor(p+P{3,4},ink,scale*1.1);cursor(p,col,scale);
 line(p,p+P{33,29}*scale,1.7,white);
}
void parameters(){
 float f=phase(6,7),z=1.055-.045*ease(f);
 art(17,z,.71,.33);
 auto pos=[&](P p){return p*z+P{1363,356}*(1-z);};
 P tip=pos({867,495}),eye=pos({1462,356}),mouth=pos({1372,528}),memory=pos({962,366});
 rect(0,0,1082,1080,ink*.89,10);
 txt("一路向北 / GPT-6.3-Astra",{105,133},6,35,ice,0,2);
 float step=2*M_PI*f;
 Col violet=0xc7acff;
 P origin[]={mouth,eye,memory,tip};
 S names[]={"VOICE","VISION","MEMORY","LOVE"};
 for(int j=0;j<4;j++){
  float y=238+103*j,start=.014+.205*j;
  float elapsed=f-start,load=smooth(elapsed,.065,.258),run=smooth(elapsed,0,.179);
  float live=smooth(elapsed,-.057,0)*(1-smooth(elapsed,.204,.35));
  Col tint=j==3?pink:j==2?violet:ice;
  P jack{764,y-6},p=origin[j];
  auto wire=[&](float u){return bezier(p,p+P{-127,-142+j*38.f},jack+P{167,36-22*j},jack,u);};
  if(elapsed>0){
   for(int i=0;i<60;i++)line(wire(i/60.f),wire((i+1)/60.f),1.5,tint*(.15+.49*live));
   comet(wire,run,.45,tint,4);
   star(wire(run),12+31*live,white);
  }
  glow(jack,98,tint*(.66*live));arc(jack,10,tint,1.8);
  txt(names[j],{108,y+5},0,27,white*(.59+.41*live),0,3);
  if(j==0){
   for(int i=0;i<59;i++){
    float val=spec[(i+7)%42]*sin((i+.5)*3.14/59);
    float x=267+5.52*i,h=2+val*26*load;
    line({x,y-h},{x,y+h},3.45,i<59*load?ice:white*.28);
   }
   for(int i=0;i<4;i++){
    float u=frac(f*5+i*.25);
    arc(mouth,24+135*u,ice*((1-u)*live),2.3,2.54,1.34);
   }
  }else if(j==1){
   for(int i=0;i<34;i++){
    float x=263+i*9.7,h=7+13*(.5+.5*sin(i*.67-14*step))*load;
    rect(x,y-h,6,2*h,i<34*load?0x90eeff:white*.18);
   }
   for(P e:{eye,pos({1290,443})}){
    float r=24+81*(1-load);
    glow(e,100,ice*live*.35);
    for(int i=0;i<6;i++)arc(e,r+9,ice*(.89*live),2.7,i*tau/6+3*step,.74);
    arc(e,25,white*live,2);star(e,17*live,white*(.63*live));
   }
  }else if(j==2){
   for(int i=0;i<16;i++)for(int k=0;k<3;k++)
    rect(265+i*20.6,y-16+k*12,17,9,i*3+k<48*load?violet*(.57+.43*spec[i+5]):white*.19);
   armillary(memory,57+37*(1-load),t*3.8,violet,live);
   fountain(memory,sat(elapsed*3.8),298,violet,47);
  }else{
   float reach=0;
   for(int i=0;i<45;i++){
    float x=265+7.22*i,h=sin(3.14*i/45)*sin(i*.88-step*4);
    float b=y-20*h*reach;
    line({x,b-4},{x+3,b+4},2.5,i<44*reach?pink:white*.21);
   }
   P prev;float fade=smooth(elapsed,0,.14);
   for(int i=0;i<105;i++){
    float v=i/104.f,crack=ramp(9.42,9.78);
    P h=tip+P{6,-73}+heart(tau*v,53)*fade+pol(crack*162*rnd(i/5),i/5*2.39);
    if(i>0&&(i%5||crack==0))line(prev,h,3,pink*(fade*(1-crack)));
    prev=h;
   }
   float miss=exp(-abs(t-9.42f)*19);
   glow(tip,134,pink*(live*.79+.19*miss));star(tip,37*live+14*miss,white);
   if(t>=9.42){float r=sat((t-9.42)/.36);arc(tip+P{6,-73},55+98*r,pink*((1-r)*.76),2.1,-.2,5.1);}
   glow({660,y-2},73,pink*(.47*miss));
  }
  txt(j==3?"NULL":num(round(load*100),3)+"%",{701,y+8},0,j==3?30:25,j==3?Col(0x99667d):white,1,1);
 }
 auto follow=[&](float u){
  float n=clamp((u-.08)/.205,0.,3.8);int i=min(3,int(n));
  float w=smooth(n-i,.18,.98);
  if(u<.08)return bezier({966,97},{822,94},{842,229},{764,232},ease(u/.08));
  if(i==3)return bezier({764,541},{779,623},{938,548},tip,smooth(n,3,3.8));
  return P{764+53*sin(w*3.14),232+(i+w)*103};
 };
 pointer(follow,f,.803,ice,.84);
 rect(0,535,1380,545,ink*.64,16);
 lyric("Fill in my","DATA  PARAMETERS",{109,721},since(6),white,0,109);
}
void callTitle(){
 alpha=ramp(16.27,16.55);
 rect(0,396,1610,684,ink*.97,16);glow({510,886},829,ink*.9);
 // Reveal a slanted slice of the joined letters, with a warm leading edge.
 auto writeRun=[&](int id,P base,float size,float start,float end,Col color,float slope){
  Glyph &g=gly(9,65+id);
  float u=sat((t-start)/(end-start)),z=size/g.em;
  float f=.65*u+.35*ease(u);
  P pos=base+P{0,12*(1-f)};
  auto point=[&](float x,float y){return pos+P{x*z,y*z}.rot(slope);};
  for(int j=0;j<36;j++){
   float y0=j/36.f,y1=(j+1)/36.f;
   float stop=sat(1.19*f-.16*y0);
   if(stop<=0)continue;
   auto strip=[&](float a,float b,Col col){
    if(b<=a)return;
    float x0=g.l+a*g.w,x1=g.l+b*g.w,top=g.t+y0*g.h,bot=g.t+y1*g.h;
    quad(point(x0,top),point(x1,top),point(x1,bot),point(x0,bot),col,1,
     P{g.x+a*g.w,g.y+y0*g.h}*(1.f/4096),P{g.x+b*g.w,g.y+y1*g.h}*(1.f/4096));
   };
   float hot=max(0.f,stop-.079f*(1-ramp(end-.05,end+.11)));
   strip(0,hot,color);strip(hot,stop,white);
  }
  if(u>0&&u<1){
   P tip=point(g.l+g.w*sat(f*1.19-.086),-47+29*sin(29*f));
   float a=sin(u*3.141593);
   star(tip,22*a,white);glow(tip,91,amber*(a*.76));
   for(int j=0;j<12;j++)dot(tip+P{-64*rnd(j),34*sin(j*21+u*5)},2.2*a,gold*(.75*a));
  }
  return g.len*z;
 };
 writeRun(0,{135,663},156,16.335,16.93,white,-.085);
 float w=writeRun(1,{98,853},226,16.86,17.68,0xffdc97,-.058);
 float m=writeRun(2,{103+w,853-w*.058f},174,17.62,18.09,white,-.058);
 P end{120+w+m,853-(w+m)*.058f};
 float mark=ramp(18.10,18.27);
 txt("D",end,9,157*(1+.28*sin(mark*3.14)),gold*mark,0);
 star(end+P{26,-28},53*sin(mark*3.14159),white);
 auto curl=[&](float a){return bezier({89,910},{363,825},{802,945},end+P{6,74},a);};
 float q=ramp(17.55,18.33);
 for(int j=0;j<112;j++){
  float a=j/112.f;
  if(a<q)line(curl(a),curl(min(q,a+1.f/112)),.7+3*sin(6.28*a)*sin(6.28*a),gold*(.84*sin(3.14159*a)));
 }
 txt("一路向北 / GPT-6.3-Astra",{119,981},6,36,white,0,2,ramp(17.79,18.58));
 if(t>18.28){
  auto beam=[&](float u){return bezier(curl(1),{1280,906},{1182,571},{1455,582},u);};
  float a=ramp(18.28,19.26);comet(beam,a,.54,amber,5);star(beam(a),38,white);
 }
 alpha=1;
}
float slide(float u){return smooth(u,.548,.742)+.055*sin((u-.742)*44)*exp(-max(0.f,u-.742f)*18)*(u>.742);}
P handset(P o,float u){return o+P{-91+182*slide(u),0};}
void switchbar(P o,float f,S a,S b,Col on){
 float sw=sat(slide(f));P p=handset(o,f);
 for(int i=0;i<2;i++){
  float z=i?sw:1-sw;
  txt(i?b:a,o+P{i?91:-91,-51},3,49+z*18,white*(.45+.55*z));
 }
 line(o-P{91,0},o+P{91,0},4,white*.54);
 line(o-P{91,0},p,5,on);
 for(int j:{-1,1})arc(o+P{91.f*j,0},13,white*.82,2);
 dot(p,19,ink);arc(p,18,on,3);dot(p,11,on);glow(p,83,on*.9);
}
template<class Path>void operate(Path inbound,P o,float f,Col col,float dir=1){
 auto track=[&](float u){
  if(u<.47)return inbound(u/.47f);
  if(u<.548)return handset(o,0)+P{6,-8}*sin((u-.47)/.078*3.14159);
  if(u<.76)return handset(o,u);
  float a=(u-.76)/.24;
  return bezier(handset(o,.76),o+P{135,-25},o+P{188,107},o+P{105+99*dir,121},ease(a));
 };
 pointer(track,f,.548,col,1.21);
 float g=sat((f-.742)*5.3);
 if(g>0)arc(o+P{91,0},15+96*g,col*(1-g),3);
}
void electric(float f){
 photo=34;secondPhoto=35;
 float zoom=1+.047*sin(f*3.14);
 float X=960*(1-zoom),Y=631*(1-zoom)-34;
 auto screen=[&](float x,float y){return P{X+1920*(x/1672)*zoom,Y+1080*(y/941)*zoom};};
 rect(X,Y,1920*zoom,1080*zoom,white,34);
 dust(.31,white,1.24);
 rect(0,0,1920,210,ink*.61,7);
 glow({204,272},520,ink*.69);

 int n=lround(t*60)+300;
 auto settle=[&](float x){return smooth(n-24*x,3073,3087);};
 auto color=[&](float u){Col a=ice;a.r+=(amber.r-a.r)*u;a.g+=(amber.g-a.g)*u;a.b+=(amber.b-a.b)*u;return a;};
 auto current=[&](float x){return color(smooth(n-24*x,3067,3087));};
 Col c=color(smooth(n,3052,3080));
 int onset[]={2969,2997,3025,3052,3080,3107,3121};
 int pitches[]={9,8,19,10,17,20,2};
 P ctrl{212,318};
 // A perspective fan with a pivot and a moving front face for each key.
 const int keys=28;
 float sweep=sin(f*5.2-1.4)*.06;
 auto keypos=[&](float i,float d,float amount,float u){
  float v=(i-14)/14;
  float rollout=smooth(u,abs(v)*.078,.128+abs(v)*.078);
  float x=960+(680+318*d)*v;
  float y=547+194*d+32*(1-v*v)+sweep*v*211+amount*(4+d*29)+(1-rollout)*(73+47*d);
  return P{x,y};
 };
 auto energy=[&](float i,float u){
  float val=0;

  for(int j=0;j<7;j++){
   float age=n-onset[j],dist=i-pitches[j];
   if(age>=0)val+=exp(-dist*dist*1.3)*ease((age+1)/3)*(1-ease((age-3)/8));
  }
  return sat(val);
 };
 for(int black=0;black<2;black++)for(int i=0;i<keys;i++){
  if(black&&(i%7==2||i%7==6))continue;
  Col c=current((i+.5)/28.f);float m=energy(i,f)*(.87f+.22f*pulse+.07f*treble);
  alpha=smooth(f,0,.146);
  float left=i+(black?.706:.024),right=i+(black?1.294:.976),d=black?.588:1;
  auto at=[&](float u,float v){return keypos(u,v,m,f)-P{0,black?19:0};};
  P a=at(left,0),b=at(right,0),e=at(left,d),g=at(right,d);
  P h{0,black?24:31};
  quad(e,g,g+h,e+h,Col(black?0x050619:0x444675));
  quad(a,b,g,e,Col(black?0x13132c:0xc6d0ed));
  quad(a,b,g,e,Col(black?0x524c85:0xffffff)*.91,7);
  quad(a,b,g,e,c*sat(.11+1.22*m));
  line(b,g,1.7,white*.55);line(g,e,2,white*.89);
  if(!black){
   P p=mixP(e,g,.5)-P{0,32};glow(p,113,c*m);star(p,48*m,white*m);
   line(e+h,g+h,2.4,c*(.41+.58*m));
  }
 }
 alpha=1;
 rect(X,Y,1920*zoom,1080*zoom,white,35);
 // Reflected light at the exact key contact positions, in plate coordinates.
 P tips[]={screen(401,563),screen(495,586),screen(556,609),screen(608,582),screen(1009,597),screen(1127,606),screen(1184,573),screen(1323,575)};
 for(P p:tips){
  int j=clamp(int(14+(p.x-960)*14/784),0,27);
  float m=energy(j,f);Col c=current((j+.5)/28.f);
  P key=keypos(j+.5,.54,m,f);
  glow(p,158,c*(.19+.85*m));
  arc(p,14+66*(1-m),c*m,2,0,tau,.28);
  star(p,13+41*m+12*m*pulse,white*(.42+.58*m));
  if(m>.16)arc(p,21+82*(1-pulse),c*(m*pulse*.82),2.6,0,tau,.30);
  if(m>.14)line(p,key,3,c*(.76*m));
 }
 // A chord sweeps from one edge to the other as the circuit closes.
 if(n>=3073&&n<=3114){
  float pos=(n-3080)/24.f;
  for(int j=0;j<28;j++){
   float v=exp(-pow((j-27*pos)*.55,2));
   P p=keypos(j+.5,.94,energy(j,f),f);
   glow(p,119,amber*v);star(p,v*32,white*v);
  }
 }
 // The travelling front folds each negative half-cycle before settling.
 auto wave=[&](float x,float layer,float u){
  float s=sin(15.71*x-15*u+.123*layer);
  float fold=smooth(n-13*x,3056,3079);
  float dc=settle(x);
  float folded=.47-sqrt(s*s+.008);
  float y=(77+4*layer)*(s+(folded-s)*fold)*(1-dc);
  return P{160+1600*x,450+y+layer*(3.1+3.4*dc)};
 };
 float close=smooth(n,3130,3150);
 alpha=1-close;
 for(int j=-5;j<=5;j++){
  P prev=wave(0,j,f);
  for(int l=1;l<=280;l++){
   float x=l/280.f;
   P next=wave(x,j,f);
   Col tint=current(x);
   if(!j){line(prev,next,12,ink*.28);line(prev,next,6,tint*.66);}
   line(prev,next,j?1.5:3.4,j?tint*(.85-.065*abs(j)):white);
   prev=next;
  }
 }
 float drive=smooth(n,3063,3100);
 for(int i=0;i<11;i++){
  float u=frac((i+.5)/11+.062*sin(f*18)*(1-drive)+.63*pow(max(0.f,(n-3063)/60.f),2)/(1+max(0.f,(n-3063)/60.f)));
  P p=wave(u,(i%3-1)*3,f);
  float spark=.46+.34*sin(t*11+i)+.2*treble;
  float vis=ease(u*22)*ease((1-u)*22);
  glow(p,73,current(u)*(.61*vis)); star(p,11+18*spark,white*vis);
  for(int k:{-1,1})line(p+P{18,0},p+P{6,k*8.f},2.4,amber*(settle(u)*vis));
 }
 // Each note follows one key's attack, not the oscillation of its decay curve.
 for(int i=0;i<7;i++){
  float u=(n-onset[i])/27.f;
  if(u<0||u>1)continue;
  float x=(pitches[i]+.5)/28.f;
  P p=keypos(pitches[i]+.5,.81,0,f),q=wave(x,0,f);
  auto fly=[&](float a){return bezier(p,p+P{32,-106},q+P{-64,59},q,a);};
  float fade=ease(u*6)*(1-ease((u-.7)/.3));
  comet(fly,u,.30,current(x)*fade,2.4);
  note(fly(u),.84+.41*sin(u*3.14),-.33+.44*u,white*fade,i%3==1);
  glow(q,112,current(x)*(.76*ease((u-.52)/.31)));
 }
 for(int i:{0,1}){
  P p=wave(i,0,f);
  arc(p,27,current(i),2);dot(p,13,ink);star(p,30,white);
 }
 if(n>=3072&&n<=3110){
  float u=sat((n-3072)/38.f),fade=sin(u*3.14159);
  P p=wave(u,0,f);
  star(p,57*fade,white);glow(p,155,amber*fade);
 }
 alpha=1;
 for(int side:{-1,1}){
  auto song=[&](float u){return bezier({960+side*370.f,602},{960+side*745.f,515},{960+side*519.f,130},{960+side*917.f,185},u);};
  for(int j=0;j<5;j++){
   float u=frac(f*1.82+j*.2);
   P h=song(u);float fade=sin(u*3.14159);
   alpha=fade*.19*(1-smooth(416-h.x,0,93)*smooth(445-h.y,0,112));
   comet(song,u,.092,c,2.8);note(h,.78+.48*fade,side*(u-.32),j%2?white:c,j==1);
  }
 }
 alpha=1;glow({1633,123},443,ink*.83);
 float status=smooth(n,3071,3087);
 txt("ALTERNATING CURRENT",{1774,162-9*status},0,25,ice*(1-smooth(n,3070,3078)),1,4);
 txt("DIRECT CURRENT",{1774,171-9*status},0,25,amber*smooth(n,3078,3086),1,4);
 txt("02   /   SIGNAL",{88,85},0,20,white*.87,0,2);
 line({88,102},{151,102},2,c);
 auto meter=[&](float u){return P{1632+190*u,78+(wave(u,0,f).y-450)*.26f};};
 for(int j=1;j<=96;j++)line(meter((j-1)/96.f),meter(j/96.f),2,current(j/96.f));
 glow(meter(frac(t*1.72)),47,c*.78);
 float slider=.548+.194*sat((n-3052)/28.f);
 switchbar(ctrl,slider,"AC","DC",c);
 auto track=[&](float frame){
  if(frame<=3010)return bezier({1463,483},{1370,705},{892,756},{691,617},smooth(frame,2957,3010));
  if(frame<=3047)return bezier({691,617},{615,449},{267,516},{121,318},smooth(frame,3010,3047));
  if(frame<=3080)return ctrl+P{-91+182*smooth(frame,3052,3080),0};
  return bezier({303,318},{359,325},{338,427},{469,451},smooth(frame,3080,3100));
 };
 alpha=smooth(n,2957,2966)*(1-smooth(n,3083,3099));
 pointer([&](float u){return track(u*193+2957);},(n-2957)/193.f,95/193.f,c,1.13);
 alpha=1;
 if(n>=3074&&n<=3100){
  float q=smooth(n,3074,3098);
  auto link=[&](float u){return bezier({303,318},{275,404},{121,328},wave(0,0,f),u);};
  comet(link,q,.45,amber*(1-q),3);star(link(q),37*(1-q),white);
  arc({303,318},19+63*q,amber*(1-q),2);
 }
 if(n>=3121){
  P a=keypos(2.5,.92,0,f);
  float q=smooth(n,3121,3150);
  auto path=[&](float x){return bezier(a,{158,377},{509,461},{960,444},x);};
  glow(a,201,amber*(1-q));star(a,64*(1-q),white);
  comet(path,q,.37,amber,5);star(path(q),43,white);
  arc({960,444},275,white*(.63*close),2,0,tau*close,.47);
  arc({960,444},122,ice*close,2,0,tau*close);
 }
 caption();
}
void cog(P o,float r,int n,float angle,Col c){
 arc(o,r,c,2.8);arc(o,r*.84,c,1.4);arc(o,r*.29,c,2);
 for(int j=0;j<n;j++){
  float a=angle+tau*j/n;
  P u=pol(r,a),v=u.rot(1.57)*(.98*tau/n*.27);
  quad(o+u-v,o+u+v,o+u*1.12+v*.68,o+u*1.12-v*.68,c);
  if(j%(n/6)==0)line(o+u*.29,o+u*.84,r*.072,c);
 }
}
void timepiece(float f){
 auto timeTurn=[](float u){u=min(u,.952f);return .57*u+1.6*smooth(u,.49,.87);};
 float age=timeTurn(f),rewind=smooth(f,.52,.86);
 float shift=smooth(f,.46,.90);
 Col c=rewind<.5?ice:amber;
 P mid{960,418};
 photo=32;secondPhoto=33;rect(0,0,1920,1080,white,33);
 // Near field: a constellation ribbon passes behind the rotating bezel.
 for(int j=0;j<4;j++){
  float turn=j*.73-age*.51;
  float w=943+73*j;
  P prev;
  for(int i=0;i<=188;i++){
   float a=i*tau/188;
   P p=mid+P{w*cos(a),178*sin(a)}.rot(.11*sin(turn*3)+.25*(j-1.5));
   if(i)line(prev,p,1.5,c*.39);
   prev=p;
  }
  for(int k=0;k<14;k++){
   float a=k*tau/14+turn;
   P p=mid+P{w*cos(a),178*sin(a)}.rot(.11*sin(turn*3)+.25*(j-1.5));
   star(p,8+18*spec[(k*3+j)%42],white*.85);
  }
 }
 // Numbers falling out of the old orbit drift away like pages of a calendar.
 for(int j=0;j<32;j++){
  float q=frac(rnd(j+411)+age*.62);
  float a=rnd(j+612)*tau-1.75*q;
  P p=mid+pol(342+990*q*q,a);
  float s=sin(q*3.14159);
  P u=pol((8+18*q)*s,a-.35),v=u.rot(1.57)*(.58*sin(9*q+j));
  quad(p-u-v,p+u-v,p+u+v,p-u+v,c*(.71*s));line(p-u-v,p+u-v,1.6,white*s);
 }
 dot(mid,356,ink*.74);
 glow(mid,453,blue*.28);
 arc(mid,354,gold*.73,3.2);
 for(int j=0;j<120;j++){
  float a=j*tau/120-.11*age;
  P q=mid+pol(332,a);
  dot(q,j%5?1.7:4.3,amber*.91);
  if(j%10==0)star(q,13,white);
 }
 for(int j=0;j<12;j++){
  float a=j*tau/12-age*.39;
  P u=pol(1,a),v=u.rot(1.57);
  P o=mid+u*350;
  quad(o-u*12,o+v*7,o+u*20,o-v*7,c*.9);
  line(o-u*12,o+u*20,1.6,white);
 }
 arc(mid,349,c,2.2);arc(mid,339,gold*.6);
 ticks(mid,317,c,120,1,-age*1.2);
 arc(mid,228,c*.43);arc(mid,221,gold*.45);
 for(int i=0;i<6;i++){
  float a=i*tau/6-age*.51;
  arc(mid,360,i%2?amber:ice,3,a,.67);
  star(mid+pol(360,a),14+hit*9,white);
 }
 S roman[]={"XII","I","II","III","IV","V","VI","VII","VIII","IX","X","XI"};
 for(int j=0;j<12;j++){
  P p=mid+pol(274,j*tau/12-1.5708);
  txt(roman[j],p+P{0,16},3,43,white);
 }
 cog(mid+P{48,68},104,36,age*2.5,c*.76);
 cog(mid+P{-87,-72},78,24,-age*3.75,amber*.59);
 cog(mid+P{63,-103},49,18,-age*5,c*.48);
 // Polished rings around the balance wheel and flywheel.
 for(int i=0;i<2;i++){
  P hub=mid+(i?P{-87,-72}:P{48,68});float rad=i?78:104;
  for(int j=0;j<6;j++){
   float a=j*tau/6+age*(i?-3.75:2.5);
   dot(hub+pol(rad*.74,a),4.4,white);
   arc(hub,rad*.91,amber*.76,2,a,.55);
  }
  arc(hub,.49*rad,amber*.85,1.5);
  dot(hub,11,0xac8347);dot(hub+P{-3,-3},6,gold);
 }
 for(int j=0;j<3;j++){
  float r=frac(.87*age+j/3.f);
  arc(mid,361+405*r,c*(.69*(1-r)),1.9);
 }
 auto end=[&](float u){return mid+pol(292,-.65-tau*timeTurn(u));};
 for(int j=0;j<2;j++){
  float angle=j?-.65-tau*age:.44-age*2.1;
  P head=mid+pol(j?292:184,angle),side=pol(j?7:12,angle+1.57);
  quad(mid-pol(43,angle),mid+side,head,mid-side,j?Col(0xff4774):white);
  line(mid,head,1.8,gold);
 }
 // Illuminate the moving radius through both landscapes.
 if(f>.48){
  float pulse=smooth(f,.48,.54)*(1-smooth(f,.85,.93));
  for(int j=0;j<8;j++){
   float a=-.65-tau*age+.012*j;
   line(mid+pol(297,a),mid+pol(1230,a),3,amber*((.68-.08*j)*pulse));
  }
  for(int i=0;i<117;i++){
   float d=frac(age*3+rnd(i));
   P p=mid+pol(336+819*rnd(i*78),-.65-tau*age+.47*d);
   star(p,(13+14*rnd(i))*(1-d),gold*pulse);
  }
 }
 dot(mid,21,ink);arc(mid,22,gold,3);
 star(mid,44,white);star(end(f),26,c);
 comet(end,f,.069,c,4.8);
 int year=2026-round(3039*(.27f*f+.73f*smooth(f,.428,.868)));
 if(year<=0)year--;
 glow({1637,183},468,ink*.97);
 txt(num(abs(year),4),{1640,202},3,93,white,.5,2);
 txt(year>0?"A.D.":"B.C.",{1640,259},0,32,c,.5,5);
 auto guide=[&](float u){
  if(u<.19)return bezier({188,168},{395,593},{788,73},end(.19),ease(u/.19));
  if(u<.77)return end(u);
  return bezier(end(.77),{1174,547},{1530,260},{1628,345},ease((u-.77)/.23));
 };
 pointer(guide,f,.19,ice,1.27);
 if(f>.66)fountain(mid,sat((f-.66)*3.6),969,gold,174);
 rect(0,752,1920,328,ink*.77,8);glow({960,964},522,ink*.51);
 meta("SIGNAL",2,c);caption();
}
void signalCut(){
 if(idx<26){electric(phase(24,26));return;}
 if(idx>=28){timepiece(phase(28,30));return;}
 float f=phase(26,28),sw=sat(slide(f));
 art(3,1.13+.64*f,.68,.142,.91);
 for(int i=0;i<30;i++){
  float h=36*ease(f*1.21+sw*.38-rnd(i)*.62);
  rect(0,i*36,1920,h,ink*.94);
 }
 P o{960,444},ctrl{248,407};
 arc(o,275,white*.63,2,0,tau,.47);arc(o,122,ice,2);ticks(o,140,white,80,1,-f*6);
 for(int i=0;i<9;i++)arc(o,178+12*i,pink*.73,2,t*4+i,.77);
 star(o,45+24*hit,white);glitch=.16*hit;
 float hand=ramp(50.36,51.19);
 P pivot=mixP(o,{960,418},hand);
 P end=pivot+pol(292*hand,-.65-2.6*(1-hand));
 line(pivot,end,5,amber);star(end,32,amber);
 switchbar(ctrl,f,"ON","OFF",ice);
 auto approach=[&](float u){return bezier({1360,291},{1044,683},{425,67},handset(ctrl,0),ease(u));};
 operate(approach,ctrl,f,ice);meta("SIGNAL",2);caption();
}
void identityCut(){
 int m=(idx-56)/2;
 float f=phase(56+2*m,58+2*m),sw=sat(slide(f));
 int pic[]={1,9,8};art(pic[m],1.03+.17*f,.33,m==0?.16:m==2?.46:.5,.86);
 if(m==1){mono=sw*.83;glow({960,240},950,gold*(1-sw)*.6);}
 rect(772,0,1148,1080,ink*.98,9);
 P o{1460,447},ctrl=o+P{0,113};
 ticks(o,261,orchid,80,1,t*.4);arc(o,247,white*.5);
 arc(o,257,pink,5,-M_PI/2,tau*f);dust(.6);
 S modes[]={"F","M","AM","PM","S","M"};
 for(int i=0;i<2;i++){
  float q=i?sw:1-sw;
  txt(modes[2*m+i],o+P{0,34+(i?1:-1)*(1-q)*102},6,115*(.86+.14*q),white*q);
 }
 P a=ctrl-P{73,0},b=ctrl+P{73,0};
 line(a,b,3,white*.63);line(a,mixP(a,b,sw),4,pink);
 P ball=mixP(a,b,slide(f));glow(ball,94,pink);dot(ball,14,pink);arc(ball,20,white*.9,1.6);
 auto path=[&](float u){
  float theta=-.62+m*2.08;
  auto rim=[&](float z){return o+pol(250,theta+z*2.12);};
  if(u<.177)return bezier({1664,681},{1844,540},rim(0)+pol(115,theta-1.57),rim(0),ease(u/.177));
  if(u<.35)return rim((u-.177)/.173);
  if(u<.548)return bezier(rim(1),o+P{-262,219},a+P{-46,-74},a,ease((u-.35)/.198));
  if(u<.76)return mixP(a,b,slide(u));
  return bezier(mixP(a,b,slide(.76)),b+P{110,45},o+P{347,64},{1664,681},ease((u-.76)/.24));
 };
 pointer(path,f,.548,ice,1.18);
 if(f>.735){
  float v=sat((f-.735)*4.5);
  arc(b,19+98*v,pink*(1-v),3);fountain(b,v,238,orchid,28);
 }
 meta("IDENTITY",5,blue);caption();
}
