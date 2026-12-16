void crane(P,float,Col,float);
void lyric(S top,S word,P p,float a,Col col,float align=0,float size=148){
 float maxW=align>0?1570:word=="DATA  PARAMETERS"?1050:847;
 size=min(size,(maxW-2*word.size())/width(word,5,1));
 float w=width(word,5,size,2);
 txt(top,p,1,64,white,align,0,.23+4*a);
 float pulse=(idx==2||idx==10)?exp(-since(idx)*5):0;
 txt(word,p+P{0,size*.91f+18},5,size*(1+.085*pulse),col*((idx==1||idx==9)?.52:1),align,2,pop((a+.06)*2.4));
 float x=p.x-align*w;
 line({x,p.y+size+42},{x+pop(a*2.3)*w,p.y+size+42},2,col*.76);
 txt(caps[idx].zh,{p.x,p.y+size+112},4,49,white,align,6);
}
#include "birth.h"
void startFilm(){
 P o{960,445};
 if(idx==0){
  float a=phase(0,1),b=ease(a*5-.45);o={1350,507};
  sky(pink,o);
  for(int k=-7;k<=7;k++){
   float y=510+k*54;
   P p{812+abs(k)*31.f,y},q{1080+abs(k)*33.f,y};
   line({0,y+200},p,1,blue*.47);line(p,q,1,pink*.56);line(q,o,1,pink*.44);
   float f=frac(t*1.6+rnd(k+14));P spark=p+(q-p)*f;star(spark,5+spec[k+15]*12,ice);
  }
  rect(0,0,1024,1080,ink*.97,10);
  dot(o,300,ink);glow(o,590,pink*(.29+.61*b));ticks(o,305,white*.68,96,1,.24*t);
  arc(o,284,pink,2,-M_PI/2,tau*pop(a));arc(o,187,white*.23,21,-1.18,5.5);
  arc(o,187,pink,21,-1.18,5.5*pop(a*2));line(o-P{0,225},o+P{0,7},24,white);
  cursor(o+P{161,134}*(1-pop(a*3)),ice,1.35);
  star(o,75*hit,white);lyric("Switch on the","POWER  LINE",{133,414},t,white,0,143);
  txt("01   /   0"+S(b>.51?"1  ONLINE":"0  STANDBY"),{137,232},0,24,pink,0,3);
 }else if(idx<3){
  float f=phase(1,3);
  art(16,1+.063*ease(f),.5,.44);
  o={960,572};
  for(int j=0;j<72;j++){
   float u=frac(rnd(j+18)+f*.79),a=u*3.35-.35;
   float r=263+578*rnd(j+272),side=j%2?1:-1;
   P p=o+P{side*r*cos(a*.48f),-r*.8f*sin(a)+215};
   float z=sin(u*3.14159)*(.45+.55*rnd(j+13));
   P h=pol(24*z,a*side+j+f*5),l=h.rot(1.57)*.213;
   quad(p-h,p+l,p+h,p-l,gold*(.7*z));line(p-h,p+h,1.1,white*z);
   if(j%6==0)star(p,13*z,white);
  }
  glow(o,270,gold*(.18+.51*hit));
  rect(0,550,1920,530,ink,8);
  lyric("Remember to put on","PROTECTION",{960,771},since(1),white,.5,128);
 }else if(idx==3){
  float f=phase(3,4);sky(blue,{1190,546});
  auto board=[&](float x,float z){
   P u=P{x-4,z-4}.rot(.4-.64*f);
   float depth=1+u.y*.066f;
   return P{1270+u.x*115*depth,590+u.y*56*depth};
  };
  for(int j=0;j<8;j++)for(int i=0;i<8;i++){
   P p=board(i,j),a=board(i+1,j),b=board(i+1,j+1),c=board(i,j+1);
   quad(p,a,b,c,((i+j)%2?Col(0xbba9ff):Col(0x18132d))*.77);
   line(p,a,1,white*.73);line(p,c,1,white*.63);
  }
  for(int j=0;j<8;j++){
   float a=sat(f*3.4-j*.24);if(a==0)continue;
   P p=board((j%4)*1.75+1.5,j<4?1.5:5.5);float r=j<4?.77:1;
   Col c=j<4?pink:white;
   glow(p,121,c*.46);arc(p,64,c,2,0,tau,.35);
   p.y-=630*(1-pop(a));
   auto part=[&](float w,float z){return p+P{w*r,-z*r};};
   quad(part(-58,5),part(-20,83),part(20,83),part(58,5),c);
   line(part(-58,4),part(58,4),13,c);line(part(-32,81),part(32,81),10,c);
   dot(part(0,123),40*r,c);dot(part(-12,138),9*r,white*.59);
   if(j==6)star(part(0,193),35,ice);
   if(j==7)cursor(p+P{65,-80});
  }
  rect(0,0,884,1080,ink,10);lyric("Lay down your","PIECES",{123,423},since(3),white);
 }else if(idx<=5){
  float f=phase(4,6);o={541,508};sky(blue,o);
  for(int k=0;k<14;k++){
   float a=k*tau/14+t;
   arc(o,324,ice*.35,1,t,tau,.51+.39*sin(a),a);
  }
  for(int i=0;i<700;i++){
   float a=rnd(i)*tau,r=(1-ease(f*1.76-rnd(i+30)*.53))*740+54;
   P p=o+pol(r,a+t*.91);
   dot(p,1+3*rnd(i+9),i%3?white:ice);if(i%9==0)star(p,8,white);
  }
  float r=291*pop(f*1.35);
  crane(o,r,white,-.27+.18*f);
  txt("new Astra( )",{1130,277},0,31,ice,0,3);
  txt("And let's begin",{1124,405},1,63,white,0,0,pop(since(4)*2));
  txt("OBJECT",{1124,567},5,129,white,0,3,pop(f*2.6));
  txt(caps[idx].zh,{1124,848},4,51,white,0,6);
  txt("CREATION",{1124,709},5,113,pink,0,2,pop((f-.41)*4.5));
 }else if(idx==6){
  float f=phase(6,7);
  art(17,1+.034*ease(f),.71,.33);
  rect(0,0,1100,1080,ink*.86,10);
  float y=130+644*f;
  for(int j=0;j<39;j++){
   float h=130+17*j,w=j%5?10:27;
   line({1820-w,h},{1820,h},1.6,ice*(.32+.62*exp(-abs(h-y)*.018)));
  }
  line({1723,y},{1820,y},2,ice);star({1790,y},19,white);
  txt("一路向北 / GPT-6.3-Astra",{130,160},6,36,ice,0,3);
  S labels[]={"VOICE","VISION","MEMORY","LOVE"};
  for(int j=0;j<4;j++){
   float a=pop((f-j*.17)*2.6),h=275+92*j;
   txt(labels[j],{130,h},0,29,white,0,3);
   for(int i=0;i<23;i++)rect(326+16*i,h-24,10,26,(i<23*a&&j!=3)?ice:white*.19);
   txt(j==3?"NULL":num(int(a*100),3)+"%",{740,h},0,29,j==3?pink:white,0);
  }
  rect(0,500,1370,580,ink*.67,16);
  lyric("Fill in my","DATA  PARAMETERS",{133,708},since(6),white,0,109);
 }else if(idx<=8){
  genesis();
 }else{
  float f=sat(since(9)/2.204);art(5,1.5-.2*f,.5,.12,.17+.79*ease(f));
  float g=1-ease((f-.66)*3);
  for(int i=0;i<17;i++){
   float z=frac(i/17.f+f*.81);float r=85+1290*z*z*z;
   box(960-r,502-r*.55,2*r,1.1*r,(i%4?ice:pink)*(g*(.25+.72*z)),1+3*z);
   for(int k=0;k<2;k++)star({960+(k?-r:r),502+(k?-r:r)*.55f},24,white*g);
  }
  for(int i=0;i<285;i++){
   float a=rnd(i)*tau,r=90+1250*pow(frac(f*1.6+rnd(i+300)),3);
   line(C+pol(r,a),C+pol(r*1.082,a),1.4,white*g);
  }
  rect(0,470,1920,610,ink*.92,8);
  lyric("And let's begin the","SIMULATION",{960,741},since(9),white,.5,169);
  glitch=.24*hit;
 }
}
