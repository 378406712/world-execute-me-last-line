// All coordinates are in 1920 x 1080 film space. beat zero = first attack.
float since(int i){return t-caps[i].a;}
float phase(int i,int j){return sat(since(i)/(caps[j].a-caps[i].a));}
void knot(P o,float r,Col c,float tilt=0){
 P a=pol(r,tilt),b=pol(r,tilt+M_PI/2);
 quad(o-a-b,o+a-b,o+a+b,o-a+b,c,5);
}
void silver(P o,float r,float tilt){
 // Cool reflected light and a narrow bevel in shadow, aligned to the braid.
 P u=pol(1,tilt),m=o+u*(.88*r);
 for(int j=0;j<6;j++){
  P p=m+u*(j*r*.19);
  arc(p,.126*r,Col(0xb6badd)*.63,1,0,tau,.68,tilt);
 }
 m=m+u*r*1.05;
 dot(m,.16*r,0x72789a);dot(m+P{.05,-.05}*r,.062*r,white*.75);
 for(int i=-3;i<=3;i++)line(m,m+pol(r*(1.04+.07*cos(i)),tilt+i*.043),r*.045,(i%2?Col(0xaaa9bc):Col(0x646688))*.81);
 P x=pol(.82*r,tilt-1.72),y=pol(r,tilt-.15);
 P h=o+P{-.05,.08}*r;
 quad(h-x-y,h+x-y,h+x+y,h-x+y,ink*.48,5);
 quad(o-x-y,o+x-y,o+x+y,o-x+y,white*.89,12);
}
#include "score.h"
extern int secondPhoto;
void art(int id,float zoom=1,float x=.5,float y=.5,float light=1,bool overlay=false){
 if(overlay)secondPhoto=id;else photo=id;
 bool portrait=(id==1||id==3||id==8);
 float w=1920*zoom,h=portrait?w*4/3:1080*zoom;
 P at{(1920-w)*x,(1080-h)*y};
 rect(at.x,at.y,w,h,white,overlay?41:(id==13||id==31)?19:id==21?20:id==20?21:4);
 auto pin=[&](float x,float y,float r,float a){
  float s=w/(portrait?600:768);P o=at+P{x,y}*s;
  if(o.y>-120&&o.y<1150)silver(o,r*s*.59,a+sin(t*3)*.028);
 };
 switch(id){
 case 1:pin(216,172,22,1.26);pin(221,409,13,1.55);break;
 case 3:break;
 case 4:pin(344,93,16,1.04);pin(450,175,10,1.25);break;
 case 5:pin(392,69,13,1.83);pin(361,148,7,1.78);break;
 case 7:pin(298,105,9,1.3);break;
 case 8:pin(176,318,20,.99);pin(273,351,12,1.25);break;
 case 9:pin(420,91,8,1.55);break;
 }
 fill(ink*(1-light));score(id,at,w/(portrait?600:768),light);
}
void dust(float density=1,Col tint=white,float speed=1){
 for(int i=0;i<650*density;i++){
  float z=.13+rnd(i+1),u=frac(rnd(i+124)+.016*t*z*speed),w=frac(rnd(i+87)-.037*t*z*speed);
  P p{2000*u-40+sin(t*.78+i)*18*z,1160*w-40};
  float l=.55+.44*sin(i*24.6+t*(1+z));
  Col col=(i%5?tint:blue)*l;
  if(i%28==0)star(p,4+z*z*13,col,.15);else dot(p,1+z*z*2.1,col);
 }
}
void sky(Col c=blue,P p=C){
 glow(p,1200,c*.29);glow(p,560,c*(.22+.08*hit));dust(.95);
}
void ticks(P p,float r,Col c,int count=120,float amt=1,float rotation=0){
 for(int i=0;i<count;i++){
  float a=rotation+tau*i/count;float k=i%10?i%5?4:12:21;
  line(p+pol(r,a),p+pol(r+amt*k,a),i%5?1:2,c*(i%5?.48:1));
 }
}
void halo(P o,float r,Col c,float vol=1){
 arc(o,r,white*.52,1);arc(o,r+12,c*.5);
 for(int j=0;j<3;j++){float a=t*.52+j*tau/3;arc(o,r+12,c,3,a,.66);star(o+pol(r+12,a),10+hit*12,white);}
 for(int i=0;i<144;i++){
  float a=i*tau/144-t*.13,k=spec[abs(i%96-48)%48];line(o+pol(r+19,a),o+pol(r+22+55*k*k*vol,a),2,i%4?white*.56:c);
 }
}
void bars(float x,float y,float len,Col c,float h=65){
 for(int j=0;j<48;j++){float k=spec[j],w=len/48;rect(x+w*j,y-h*k*.5,w*.44,h*k+1,c*(.5+.5*k));}
}
void cursor(P p,Col c=ice,float r=1){
 auto f=[&](float x,float y){return p+P{x,y}*r;};
 quad(p,f(34,29),f(16,29),f(4,44),c);
 line(f(14,22),f(25,48),6*r,c);glow(p,76,c*.35);
}
void caption(float y=913){
 if(t>caps[idx].b||idx<12)return;
 auto &l=caps[idx];float a=since(idx),s=pop(a*5);bool big=l.key;
 rect(0,y-245,1920,1080-y+245,ink*.92,8);
 float z=big?116:82;
 float space=big?4+4*ease(a*2.1):0;
 z=min(z,(1570.f-space*(float(chars(l.en).size())-1))/width(l.en,big?5:1,1));
 // Keep the last letter of each short line visible before the next cut.
 float reveal=.49f+.51f*pop(a/min(.22f,(l.b-l.a)*.30f));
 P origin{960,y+12*(1-s)};
 txt(l.en,origin+P{0,3},big?5:1,z,ink*.74,.5,space,reveal);
 txt(l.en,origin,big?5:1,z,white,.5,space,reveal);
 star({960,y+32},8,pink);
 for(int d:{-1,1})line({960+17*d,y+32},{960+d*(34+pop(a*3)*55),y+32},1.4,pink);
 txt(l.zh,{960,y+90},4,50,white,.5,5);
}
void meta(S title,int n,Col c=ice){
 txt("0"+to_string(n)+"   /   "+title,{88,85},0,20,white*.87,0,2);
 line({88,102},{151,102},2,c);
 bars(1632,78,190,c*.95,39);
}
#include "boot.h"
void sketch(){
 bool shortFilm=false;
 float z=shortFilm?1:1+.21*ease((t-29.1333)/.42);
 P pivot{1496,507};
 rect((1-z)*pivot.x,(1-z)*pivot.y,1920*z,1080*z,white,4);
 float appear=ease((t-28.02)*5.2)*(shortFilm?1-ease((t-29.09)*6.8):1);
 P at=pivot+(P{912,503}-pivot)*z;
 float r=32*z;
 // Ink in the same colour as the line drawing, with a reflected rim.
 alpha=appear;
 knot(at+P{1.5,-1.4},r,Col(0xa4c6fa)*.7,-.26);
 knot(at,r,Col(0x0a0f33)*.96,-.26);
 float flash=exp(-pow((t-28.68)*8,2));
 star(at+P{21,-18}*z,14*flash,white*flash);
 alpha=1;opacity=-1;
}
void intro(){
 if(t<14.94){startFilm();return;}

 if(t<24.65){
  float a=t-14.94;
  if(t<16.79)art(5,1.33-.26*pop(a*.58),.5,.09);
  else if(t<20.48)art(4,1.04+.16*ease((t-16.79)/3.7),.38,.17);
  else if(t<22.783)art(3,1.31-.17*ease((t-20.48)/1.84),.84,.798);
  else art(9,1.19-.17*ease((t-22.783)/1.85),.52,.25);
  dust(.82);rect(0,420,1920,660,ink*.95,8);
  if(t>=22.783){
   float dissolve=ease((t-22.783)/.48);
   rect(0,0,1920,1080,white*(1-dissolve),18);
   alpha=dissolve*(1-ease((t-23.34)*1.55));
   halo({960,458},337,ice,.49);alpha=1;
  }
  if(t>=20.48){
   float a=t-20.48;
   alpha=1-ease((a-3.29)*2.55);
   txt("YOU",{960,825},0,29,ice,.5,6);
   txt("如果只剩最后一行，你会写什么？",{960,926},4,60,white,.5,5,sat(a*.61));
   cursor({1385,928});
   float gl=exp(-abs(t-22.30f)*13);star({1414,923},26*gl,gold);
   alpha=1;
  }
  glitch=(.48*exp(-a*5)+.18*hit)*(1-ease((t-22)*2));
  if(t>23.48){
   rect(0,0,1920,1080,white,17);
   if(t>=24.37)opacity=-1;
  }
 }else sketch();
}
#include "verses.h"
void switches(bool second){
 int k=second?56:24,m=(idx-k)/2;
 float f=phase(k+2*m,k+2*m+2),sw=ease((f-.66)*6);
 P o{960,444};Col c=second?blue:ice;
 if(m==0&&!second){
  current(f,sw);
 }else if(m==1&&!second){
  art(3,1.13+.64*f,.68,.142,.91);
  for(int i=0;i<30;i++){float h=36*ease(f*1.6-rnd(i)*.66);rect(0,i*36,1920,h,ink*.92);}
  arc(o,275,white*.63,2,0,tau,.47);arc(o,122,c,2);ticks(o,140,white,80,1,-f*6);
  for(int i=0;i<9;i++)arc(o,178+12*i,pink*.73,2,t*4+i,.77);
  star(o,45+24*hit,white);glitch=.38*hit;
 }else if(m==2&&!second){
  sw=ease((f-.56)*8);history(f,sw);
 }else if(m==3){
  sky(second?blue:pink,o);
  for(int j=0;j<22;j++){
   float r=134+j*11,tilt=j*.077+t*.47;
   arc(o,r,(j%2?c:pink)*.65,1.4,t,tau,.51+.26*sin(t+j*.14),tilt);
  }
  for(int j:{-1,1}){
   P p=o+pol(j*(320-320*ease(f)),t*3);
   star(p,46+18*hit,j==1?pink:ice);glow(p,166,j==1?pink:ice);
  }
  knot(o,56,white*ease(f*3));
 }else{
  int pic[]={1,9,8};art(pic[m],1.03+.17*f,.33,m==0?.16:m==2?.46:.5,.86);
  if(m==1){mono=sw*.83;glow({960,240},950,gold*(1-sw)*.6);}
  rect(772,0,1148,1080,ink*.98,9);
  o={1460,447};ticks(o,261,c,80,1,t*.4);arc(o,247,white*.5);
  arc(o,257,pink,5,-M_PI/2,tau*f);dust(.6);
 }
 S state[]={"AC","DC","ON","OFF","A.D.","B.C.","I","WE","F","M","AM","PM","S","M","0","1"};
 int n=m*2+(second?8:0);
 if(m!=3){
  if(!second){o={239,321};rect(58,224,352,247,ink*.79);}
  txt(state[n+(sw>.5)],o+P{0,46},6,112,white);
  P p=o+P{0,113};line(p-P{70,0},p+P{70,0},2,white*.6);dot(p+P{sw*140-70,0},13,pink);cursor(p+P{sw*140-70,0});
 }else txt(state[n+(sw>.5)],{1245,655},3,100);
 meta(second?"IDENTITY":"SIGNAL",second?5:2,c);caption();
}
#include "flight.h"
void chorus(bool broken){
 int n=broken?105:32;
 int j=idx-n;int m=j<3?0:j<6?1:j<9?2:3;
 int k=n+3*m;float f=phase(k,k+3);
 int pic[]={3,13,5,7,1,4,8,9};
 int id=pic[m+(broken?4:0)];
 if(id==13&&!caps[idx].key){sendCrane(phase(k,k+2));return;}
 float y=id==3?.127:id==8?.435:id==1?.16:.15;
 if(!caps[idx].key){
  // Follow the portrait down to the hands, then hold for the key strikes.
  float tilt=ease((phase(k,k+2)-.08)/.61);
  if(id==1)y+=.50*tilt;
  if(id==8)y+=.24*tilt;
  if(id==3)y+=.665*tilt;
  art(id,1.04+.21*(m%2?1-f:f)+.007*hit,id==3?.71:.42,y);
  dust(1,broken?red:white,2);
  if(broken){
   glitch=.075*hit;rect(0,0,1920,1080,red*.27,10);
   for(int i=0;i<42;i++){float x=1920*rnd(i),y=1080*frac(rnd(i+746)-t*.4);rect(x,y,9,28,red*.68);}
  }else{
   for(int i=0;i<4;i++)arc({960,520},490+i*26,ice*.65,1.5,t+i*1.52,.82,.75,.21);
  }
  caption();
 }else{
  float a=since(idx);Col c=broken?red:pink;
  sky(c);for(int i=0;i<28;i++){
   float r=580*frac(i/28.f+.47*a);float b=r/580;
   if(m==3)box(960-r*1.7,540-r,r*3.4,r*2,c*(1-b),2);
   else arc(C,r,c*(1-b),1.7,t,tau,m==1?1:.55,m==2?b*tau:.26);
  }
  for(int i=0;i<95;i++){float h=i*44.94;float l=frac(rnd(i)+a);line(C+pol(220+l*560,h),C+pol(240+l*690,h),1,white*.65);}
  S s=caps[idx].en;float z=min(310.f,1600/width(s,5,1));
  // The word settles first. A pair of lights then runs out along its baseline.
  float tracking=2+4*ease(a*2.8);
  float scale=min(z*(1.065f-.065f*pop(a*5)),(1690.f-tracking*(float(s.size())-1))/width(s,5,1));
  float bottom=543+scale*.32f;
  txt(s,{960,bottom},5,scale,white,.5,tracking);
  for(int side:{-1,1}){
   float span=width(s,5,scale,tracking)*.46f;
   P from{960+side*24,695},to{960+side*span*pop(a*3.3),695};
   line(from,to,1.5,c*(.48+.38*pulse));star(to,6+10*pulse,white*.82);
  }
  txt(caps[idx].zh,{960,778},4,51,white,.5,10);
  glitch=s=="EXECUTION"?.32*exp(-a*16):0;
 }
}
void metamorph(){
 int m=(idx-44)/3;float f=phase(44+3*m,47+3*m);
 P o{960,435};Col c=m==0?Col(0xc998ff):m==1?Col(0xff536d):m==2?gold:ice;
 if(m==3){
  art(23,1+.075*ease(f),.75,.43,.98);
  dust(.46,gold,1.4);
  P door{1440,468};
  for(int j=0;j<3;j++){
   float theta=j*2.094+t*.79;
   float r=(134+j*11)*(1+.075*ease(f));
   arc(door,r,gold*.7,1.7,theta,1.47);
   star(door+pol(r,theta),16,white);
  }
  glow(door,360,gold*(.24+.56*hit));star(door,46+38*hit,white);
 }else{
  sky(c,o);arc(o,325,c*.48);ticks(o,337,white*.67,90,.8,-t*.24);
  for(int j=0;j<3;j++)arc(o,520,c*.4,1,t,tau,.26+.12*j,.29*sin(t*.74+j));
  if(m<2){
   auto proj=[&](float a,float s){
    float g=cos(s),r=m==0?135*sin(s)*(1-.43*g):237*sin(s);
    P p{r*cos(a)*(1+.03*cos(6*a)),(m==0?-237:-190)*g+r*.24f*sin(a)};
    if(m==0)p.x+=g*g*54;
    return o+p.rot(m==0?.56:-.19);
   };
   for(int i=0;i<60;i++)for(int j=0;j<35;j++){
    float a=tau*i/60+t*1.4,s=M_PI*j/35;
    P p=proj(a,s),b=proj(a,s+.09);
    float breakaway=ease((f-.65)*3-rnd(i*35+j)*.62);
    P d=pol(breakaway*640,i*23+j*35+t);
    line(p+d,b+d,1.6,c*(.62+.33*sin(a)));
    dot(p+d,2.2+hit,white*(.7+.29*sin(a)));
    if(j%3==0)line(p+d,proj(a+tau/60,s)+d,1,c*.8);
   }
   P top=proj(0,0);line(top,top+P{19,-56},9,ice);
   for(int i=-3;i<=3;i++)line(top,top+P{float(i*22),float(64-abs(i)*10)},5,ice);
  }else{
   arc(o,204,gold,4,-.97,5.1,.78);
   for(int d:{-1,1}){
    P tip=o+P{d*170.f,-230-22*hit};
    line(tip,o+P{d*197.f,-31},4,gold);line(tip,o+P{d*70.f,-116},4,gold);
    line(o+P{d*70.f,-116},o-P{0,116},4,gold);
    arc(o+P{d*70.f,0},31,white,6,M_PI,M_PI);
    for(int j=-1;j<=1;j++)line(o+P{d*111.f,42+j*19.f},o+P{d*(246+34*spec[j+2]),42+j*54.f+18*sin(25*(t-81.414))*exp(-5*frac((t-81.414)*130/60))*(t>81.414)},2,gold);
    arc(o+P{d*22.f,50},22,white,4,0,M_PI);
   }
   knot(o+P{135,-122},30,white);star(o+P{0,39},15,pink);
  }
  S a[]={"Solanum","C40H56","purr()"};txt(a[m],{305,472},1,66,white);
  if(m!=2||since(50)>.31)bars(1470,437,293,c,175);txt(num(int(f*100),3)+" %",{1616,598},0,24,white);
  meta("TRANSFORM",4,c);
 }
 caption();
}
#include "dialogue.h"
// The folded reply loses its edges when the connection drops.
void crane(P o,float r,Col c,float a){
 auto p=[&](float x,float y){return o+P{x,y}.rot(a)*r;};
 float w=.33+.72*sin(t*4.9);
 P nose=p(1,-.34),head=p(.76,-.43),neck=p(.25,.08),body=p(-.06,.21),tail=p(-1,-.3);
 P top=p(-.36,-w),bottom=p(-.53,.53*w),mid=p(-.39,0),joint=p(.08,.02);
 quad(mid,top,joint,body,c*.28);quad(mid,body,joint,bottom,c*.59);
 quad(neck,head,nose,head,c);quad(tail,mid,joint,body,c*.38);
 for(auto edge:vector<pair<P,P>>{{nose,head},{head,neck},{head,joint},{neck,body},{body,tail},{tail,joint},{top,mid},{mid,body},{top,joint},{top,body},{bottom,mid},{bottom,joint},{joint,body}})line(edge.first,edge.second,1.8,c);
 glow(o,r*2.1,c*.33);
}
void fault(){
 float a=t-131.054;
 if(idx<85){
  if(idx==83){challenge(phase(83,84));return;}
  art(17,1.15+.12*phase(84,85),.76,.3,.69);mono=.55;
  rect(0,0,1200,1080,ink*.88,10);
  meta("RECONNECT",7,idx==84?red:ice);
  P p{177,454};
  txt("一路向北 / GPT-6.3-Astra",p-P{0,115},0,25,white*.85,0,3);
  txt("you.online = true",p,0,58,white,0,0,pop(since(83)*.5));
  if(idx==84){
   line({171,480},{171+615*pop(since(84)),480},4,red);
   txt("READ ONLY",{177,553},0,36,red,0,3,pop(since(84)));
  }
  caption();return;
 }
 float decay=1-ease((a-15.2)*1.15);
 if(a<4.1){sky(red);caption();}
 else {
  // Each camera move spans both dissolves. Never wrap the zoom mid-shot.
  float room=1.028+.112*ease((a-4.10)/4.12);
  float face=1.035+.108*ease((a-7.74)/4.05);
  float craneZoom=1.118-.096*ease((a-11.39)/4.72);
  float first=ease((a-7.74)/.48),second=ease((a-11.39)/.40);
  auto dissolve=[&](int id,float zoom,float y,float weight){
   if(weight<=0)return;
   float saved=alpha;
   alpha*=weight;
   art(id,zoom,.42,y,1,weight<1);
   alpha=saved;
  };
  if(first<1)art(4,room,.42,.13);
  if(second<1)dissolve(8,face,.44,first);
  dissolve(1,craneZoom,.19,second);
  // Dim once after blending to keep the exposure stable.
  fill(ink*.45);
  fill(red*.12);dust(.82,red,2);
 }
 if(a>7.73&&a<14.82){
  float v=a-7.73;
  if(v<3.65){
   fill(ink*.84);float f=v/3.65;
   for(int j=0;j<11;j++){
    float y=118+84*j;
    txt(num(j+1),{165,y},0,26,red*.74,0);
    txt(j%2?"user.presence     [ unavailable ]":"retry.connect()   [ timeout ]",{257,y},0,32,white,0,0,sat((f*13-j)*1.52));
   }
   arc({1427,515},262,red,3,-1.57,tau*f);ticks({1427,515},274,red,96,1.3,t*.27);
   txt("OFFLINE",{1427,649},0,31,red,.5,5);
   cursor({1370,405},white,3.5);glitch=.19*hit;
  }else{
   fill(ink*.66);float f=(v-3.65)/3.44;
   for(int j=0;j<16;j++){
    float r=90+930*frac(j/16.f+f*.22);
    box(960-r*1.55,540-r,3.1*r,2*r,red*(.88-r*.00084),1.6);
   }
   float shrink=ease((f-.79)*5);
   P bird=C+P{304,-198}*shrink;
   float rad=(277+hit*29)*(1-.91*shrink);
   crane(bird,rad,white,-.23);
   for(int i=0;i<int(f*7);i++)line(bird,bird+pol(rad*.51,-2.75+.24*i),2,red*.83);
   arc(C,362,red*shrink,6,-.83,.52);
   txt("UNDELIVERED",{960,893},0,42,Col(0xff879a),.5,7);
   glitch=.21+hit*.35;
  }
  return;
 }
 alpha=decay;
 int count=min(23,max(1,1+int((a-2.6)*1.72)));
 for(int j=0;j<count;j++){
  float b=j==0?a:(a-2.6-j/1.72);
  P p=j==0?P{960,425}:P{510+933*rnd(j),189+638*rnd(j+731)};
  float w=j==0?1000:628,h=j==0?408:268,sc=pop(b*6);
  float x=p.x-w/2,y=p.y-h/2;
  if(sc<.01)continue;
  rect(x+10,y+10,w,h,ink*.8);rect(x,y,w,h,0x160613);box(x,y,w,h,red,2);
  rect(x,y,w,44,red*.89);txt("EXCEPTION   /   "+num(j+1),{x+21,y+30},0,21,ink,0,2);txt("x",{x+w-36,y+29},0,23,ink);
  txt("403",{x+w*.5f,y+h*.57f},2,h*.425,white);
  txt("You cannot choose for them.",{p.x,y+.78f*h},0,h*.085,white);
  txt("无法替对方决定是否在线",{p.x,y+.92f*h},4,h*.076,red,.5,4);
 }
 if(a>=4.1){
  for(int j=0;j<23;j++){float x=rnd(j+27)*1920,y=1080*frac(rnd(j)-t*.4);line({x,y},{x+48*spec[j],y},3,red);}
  glitch=.12+.42*hit;
 }
 alpha=1;fill(ink*(1-decay));if(a>15.4)line({480,540},{1440,540},2,red*decay);
}
#include "rupture.h"
P heart(float a,float r){
 float x=16*pow(sin(a),3),y=-13*cos(a)+5*cos(2*a)+2*cos(3*a)+cos(4*a);
 return P{x,y}*(r/16);
}
#include "release.h"
void trailer(){intro();}
void compose(){

 if(idx<12)intro();
 else if(idx<24)formula();
 else if(idx<32)switches(false);
 else if(idx<44)chorus(false);
 else if(idx<56)metamorph();
 else if(idx<64)switches(true);
 else if(idx<83)chat();
 else if(idx<86)fault();
 else if(idx<105)execution();
 else if(idx<116)chorus(true);
 else if(idx<127)love();
 else finale();
}
