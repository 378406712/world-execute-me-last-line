// All beats use the final film's zero-based 60 Hz clock.
void singleOrbit(int n){
 float u=ramp(22.783,23.233),out=ramp(24.167,24.567);
 photo=9;float z=1.085-.061*ramp(22.783,24.566);
 rect(960*(1-z),438*(1-z),1920*z,1080*z,white,4);
 dust(.37);rect(0,510,1920,570,ink*.84,8);
 P o{980,450};float start=-2.84,r=362-8*exp(-abs(n-1694)*.29);
 auto ring=[&](float a,float dr=0){return o+pol(r+dr,a);};
 float len=5.61*u;
 alpha=1-out;
 arc(o,r,white*.83,2.7,start,-len);
 for(int i=0;i<60;i++){
  float a=.094*i;if(a>len)break;
  float life=1-ramp(23.7+.47*i/60,23.78+.47*i/60);
  line(ring(start-a,-7),ring(start-a,i%5?3:13),1.6,ice*life);
 }
 auto track=[&](float v){return bezier({-35,505},{340,154},{375,461},ring(start),v);};
 for(int j=-2;j<=2;j++)for(int i=0;i<100;i++){
  P d{0,j*14.f};line(track(i*.01)+d,track((i+1)*.01)+d,1.6,white*.66);
 }
 P contact=ring(start);float burst=exp(-abs(n-1709)*.17);
 if(n<1722){
  P p=track(sat((n-1667)/27.f));glow(p,118,ice*.66);
  int b=v.size();note(p,1.65,-.16,white,false);
  if(n==1694||n==1695)for(int i=b;i<v.size();i++)v[i].p.x=p.x+(v[i].p.x-p.x)*.52;
  if(n>=1709)star(contact,58*burst,ice);
 }
 alpha=1-ramp(23.77,24.16);
 txt("YOU",{960,825},0,29,ice,.5,6);
 txt("如果只剩最后一行，你会写什么？",{960,926},4,60,white,.5,5);
 cursor({1385,928});alpha=1;
 if(n>=1722)for(int d:{-1,1}){
  Col color=d<0?ice:pink;
  auto route=[&](float q){
   if(q<=1)return ring(start-5.61*q,d*24*ease(q*6));
   return bezier(ring(start-5.61,d*24),{840.f+d*63,45},{991.f+d*241,310},{960.f+d*396,723.f-d*13},ease((q-1)*2));
  };
  float a=min(1.f,(n-1722)/28.f)+.5*sat((n-1750)/14.f);
  float tail=.18*(1-out);
  for(int i=1;i<=38;i++){
   float p=max(0.f,a-tail*i/38);
   line(route(p),route(max(0.f,p+tail/38)),4,color*(1-i/39.f));
  }
  P pt=route(a);glow(pt,130,color);note(pt,1.75*(1-out),-.28,color,false);
  star(pt,12+20*out,white);
 }
 fill(Col(0x102d4f)*(out*.99));
 if(n>=1760)for(int d:{-1,1})star({960.f+d*396,723.f-d*13},29*out,ice);
}

void clasp(P p,float sz,float dir){
 float r=sz*1.02;
 dot(p+P{1,3},r+2,Col(0x271326)*.66);
 dot(p,r,Col(0x25172e));
 dot(p,r*.87,Col(0x3b182f));
 glow(p,87,Col(0xb11a46)*.46);
 arc(p,r,Col(0xffdee2),3.3,-.23,5.99);
 arc(p,r*.83,Col(0xc991ab),1.65);
 arc(p,r,white,2.1,3.29,1.65);
 float w=r*1.33;
 rect(p.x-w*.5,p.y-w*.5+1,w,w,Col(0x770524),5);
 rect(p.x-w*.5,p.y-w*.5-1,w,w,Col(0xff3152),5);
 star(p+pol(r,3.93),16+5*hit,white);

}
void reflected(int n){
 float strike=ease((n-10108)/5.f),sink=ease((n-10112)/3.f);
 float rise=ease((n-10128)/16.f);
 float down=1-rise;
 float ghost=ease((n-10125)/15.f)*(1-ease((n-10142)/16.f));
 float part=ease((n-10155)/18.f);
 if(n>=10155)dragon(false);
 int start=v.size();
 float fall=pop((n-10086)/18.f);
 secondPhoto=35;photo=30;
 rect(0,-90,1920,2560,Col(0x554459),4);
 fill(ink*.46);glow({1540,220},852,red*.34);dust(.44,white,.38);
 // Mirrored keybeds share a vanishing line. The left key stays at rest.
 for(int d:{-1,1}){
  float stroke=d==1?sink*down:0,travel=d==1?strike*down:.43*ghost;
  P base{960+d*478.f,598+(1-fall)*274};
  auto pos=[&](float x,float y,float h=0){return base+P{d*(x*(.86+.17*y)+56*y),-57+235*y-.145*x+h};};
  for(int b=0;b<2;b++)for(int j=-5;j<6;j++){
   if(b&&(j==-2||j==1||j==5))continue;
   float x=(j+(b?.5:0))*115-14,w=b?31:55;
   float h=j==0&&!b?stroke*38:0;
   P a=pos(x-w,0,b?-17:0),z=pos(x+w,0,b?-17:0),l=pos(x-w,b?.29:1,b?-17:h),r=pos(x+w,b?.29:1,b?-17:h);
   P end{0,b?26:50};
   quad(l,r,r+end,l+end,b?Col(0x171329):Col(0x504662));
   quad(a,z,r,l,b?Col(0x100e20):Col(d<0?0x9a97bc:0xd5bed3));
   quad(a,z,r,l,ink*(b?.46:.70),7);
   if(h>0)quad(a,z,r,l,scarlet*(stroke*.83));
   line(a,l,2,white*.62);line(l,r,3,white*.82);
  }
  if(d<0){
   P l=pos(-69,1),r=pos(41,1);
   quad(pos(-69,0),pos(41,0),r,l,ice*(ghost*.47));
   line(l,r,3,ice*ghost);
  }
  P touch=base+P{0,stroke*16};
  P finger=touch-P{0,162*(1-travel)};
  glow(touch,145,(d>0?scarlet:ice)*(.22+.72*travel));
  arc(touch,42+28*(1-travel),ink*.6,11,0,tau,.16);
  // Project the same measured finger (555,613) through opposite axes.
  float scale=2.13;
  P ul=finger+P{d*301.f,-348}*scale;
  rect(ul.x,ul.y,-d*486*scale,398*scale,white,36,{254/1672.f,265/941.f},{740/1672.f,663/941.f});
  clasp(finger+P{d*201.f,-375},40,d);
  glow(finger+P{d*201.f,-375},119,(d>0?red:ice)*(.22*travel));
  if(d>0){
   float pulse=n>=10113?exp(-(n-10113)*.12):0;
   star(touch,95*pulse,white);glow(touch,234,red*pulse);
   if(n>=10113)for(int i=0;i<3;i++){
    float q=ease((n-10113-i*3)/23.f);
    if(q>0)arc(touch,20+267*q,red*(1-q),3,0,tau,.22,-.14);
   }
  }
 }
 P a{1089,-30},b{844,896};line(a,b,22,ink);line(a,b,4,ice);
 line(a+P{10,0},b+P{10,0},2,white);star(mixP(a,b,.26+.45*strike),38,white);
 // Energy runs from the sounding key across the mirror, and comes back as light only.
 float phase=ease((n-10113)/28.f),echo=ease((n-10141)/25.f);
 auto path=[&](float u){return bezier({1438,619},{1275,289},{724,272},{482,598},u);};
 auto ribbon=[&](float u,int j){return path(u)+P{0,(j*14+12*sin(9*u-t*7))*sin(3.14159*u)};};
 for(int j=-2;j<=2;j++)for(int i=1;i<=96;i++){
  float u=i/96.f;
  float life=ease((phase-u+.04)*15)*(1-ease((echo-u)*4));
  Col tint=u<.5?Col(0xff6e8d):Col(0x96ebff);
  line(ribbon(u-1/96.f,j),ribbon(u,j),1.65,tint*(life*.83));
 }
 for(int i=0;i<6;i++){
  float u=.17+.132*i,life=ease((phase-u)*10)*(1-ease((echo-u+.08)*7));
  if(life>0)note(ribbon(u,(i*7)%5-2),.87+.24*life,-.19,white*life,i==1||i==4);
 }
 if(n>=10113){
  P point=path(phase);
  float amp=1-echo;
  glow(point,153,(phase<.5?scarlet:ice)*(.72*amp));
  star(point,46*amp,white*amp);
  for(int i=0;i<3;i++){
   float f=ease((n-10141-3*i)/23.f);
   if(f>0)arc({482,598},42+295*f,ice*(1-f),2.8,0,tau,.24,.14);
  }
  if(n>10141){
   auto response=[&](float u){return bezier({482,598},{562,85},{1078,641},{1440,603},u);};
   comet(response,echo,.3,ice,3);star(response(echo),38,white);
  }
 }
 rect(0,604,1920,476,ink,8);
 if(part>0)for(int i=start;i<v.size();i++)v[i].c.a*=1-part;
}
#include "vanish.h"
void secondDrop(int n){
 if(n>=10086)reflected(n);
 else{
  float z=1.12+.29*ramp(162.4,163.1)+.46*pop((n-10058)/20.f);
  Lens cam(30,214-601/(3.55556*z),z,.318);
  P eye=cam(172,214);
  glow(eye,118,red*.65);star(eye,21+31*exp(-abs(n-10058)*.14),red);
  
  if(n<10001){
   float q=pop((n-9985)/16.f);star(mixP({1420,953},eye,q),36,red);
  }
  if(n<10045){
   S word="EXECUTION";float x=960-width(word,2,249,4)*.5;
   rect(0,550,1920,530,ink*.94,8);
   for(int j=0;j<9;j++){
    float u=ease((n-10011-(j==7?5:2*min(j,8-j)))/16.f);
    float size=249-(j==7?154:228)*u;
    S l=word.substr(j,1);float w=width(l,2,249);
    P p=mixP({x+w*.5,883},eye+P{0,34},u);
    p.x+=sin(u*3.14159)*(j-4)*29;
    p.y-=sin(u*3.14159)*(j==7?0:118+122*rnd(j));
    txt(l,p,2,size,white*(j==7?1-ease((n-10037)/8.f):1-u),.5,0,1,(j-4)*sin(3.14159*u)*.38);
    x+=w+4;
   }
  }
  if(n>=10031){
   float q=pop((n-10031)/11.f),bend=ease((n-10044)/14.f),burst=ease((n-10058)/25.f);
   P h=eye+P{59+43*bend,-79},b=h+P{682,-549},a=h+P{-590,455};
   float cut=ease((n-10059)/12.f);
   line(mixP(h,b,cut),mixP(h,b,q),4,ice*(1-cut));line(mixP(h,a,cut),mixP(h,a,q),3,white*(1-cut));
   if(n>=10058)for(int i=0;i<6;i++){
    float angle=i*1.047;P u=pol(1,angle),k=u.rot(1.57);
    P pt=eye+u*(175+925*burst);
    quad(pt,pt+u*440+k*113,pt+u*391-k*135,pt,Col(0xbddbf5)*(.17*(1-burst)));
    line(pt,pt+u*440+k*113,2,ice*(1-burst));
   }
  }
 }
 if(n>=10044&&n<10120){
  float u=ease((min(n,10066)-10066)/38.f),w=cos(u*3.14159),amp=ease((n-10044)/14.f);
  P center=mixP({1080,401},{353,782},u);
  P a=center+P{-379*w,108}.rot(-.54*u),b=center+P{484*w,-361}.rot(-.54*u),c=center+P{312*w,340}.rot(-.54*u);
  if(n>=10059){fallingGlass(n,a,b,c);if(n>=10048)caption();return;}
  alpha=amp;
  P bevel{5+6*(1-abs(w)),8};
  auto edge=[&](P p,P q){quad(p,q,q+bevel,p+bevel,Col(0x253659)*.91);line(p+bevel,q+bevel,2,ice*.86);};
  edge(a,b);edge(b,c);edge(c,a);
  if(w>0){
   Col col=white*alpha;
   v.insert(v.end(),{V{a,{0,0},col,40},V{b,{1,0},col,40},V{c,{0,1},col,40}});
   for(int j=0;j<3;j++){
    P p=mixP(a,b,.31+.21*j),q=mixP(a,c,.18+.22*j);
    P h=mixP(p,q,.49)+P{16,-14};
    line(p,h,1.1,white*.45);line(h,q,1.4,ice*.32);
    line(h,mixP(h,b,.10),1,white*.39);
   }
   star(mixP(a,b,ease((n-10048)/35.f)),44,white);
  }else quad(a,b,c,a,Col(0xd2e4ff)*.72,37,{.177,.14},{.508,.40});
  line(a,b,4,white);line(b,c,3,ice);line(c,a,2,white);star(a,36,red);alpha=1;
 }
 if(n>=10048)caption();
}
