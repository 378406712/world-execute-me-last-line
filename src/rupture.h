#include "splinters.h"
void execution(){
 int k=idx-86;
 float a=since(idx),f=phase(idx,idx+1),attack=exp(-a*8);
 if(k>=12&&k<18){
  sky(red);int m=k-11;
  for(int i=0;i<6;i++)line({500+157*i,953},{635+157*i,953},6,i<m?red:white*.36);
  txt(num(m,1),{960,822},2,774+60*exp(-a*16),white);
  // Four low accents fall inside the six spoken numbers. Keep the glyphs steady.
  float accent=0;
  for(float b:{158.960f,159.660f,160.355f,161.055f})if(t>=b)accent+=exp(-16*(t-b));
  P end{635+157*(m-1),953};
  star(end,12+20*accent,white);glow(end,135,red*(.42+.52*accent));
  txt(caps[idx].en,{450,592},3,106,Col(0xff8295),.5,2);
  txt(caps[idx].zh,{1470,591},4,148);
  glitch=0;return;
 }
 float p=sat((k+f)/12),br=ease((k+f-2.1)*.115);
 P o{960,540};
 bool mirror=k>=8;float zoomPlate=1;
 if(mirror){
  float zoom=k==8?1.05+.17*f:k==9?1.53-.26*f:k==10?1.08+.24*f:k==11?1.78-.73*f:1.11+.17*f;
  zoomPlate=zoom+.11*attack;art(19,zoomPlate,.55,.284,.71);
  if(k==9)zoomPlate=1.53-.26*max(0.f,f-.052f)+.11*exp(-max(0.f,a-.05f)*8);
  rect(0,330,1920,750,ink*.96,8);
  fill(red*(.11*attack));
  glow({1062,294},304,red*(.28+.67*hit));
  star({1062,294},48+58*hit,white,-.17);
 }else{
  glow(o,1280,red*(.25+.12*br));
  txt(num(k+1),{960,834},2,844,red*.24);
 }
 // Break the retry dial into separate arcs. A detached piece tumbles as
 // it moves out with tangential momentum and gravity.
 float r=284+p*110+hit*16;
 for(int j=0;j<48;j++){
  float phi=j*tau/48-1.57,seed=rnd(j+112);
  float b=sat(((k+f)*.09-.15-.66*seed)*2.8);
  float turn=b*(rnd(j+94)-.5)*3;
  P v=pol(b*b*(280+seed*760),phi+.33)+P{0,256*b*b};
  P u=o+pol(r,phi)+v;
  auto tr=[&](float rad,float t){return u+(pol(rad,phi+t)-pol(r,phi)).rot(turn);};
  Col c=(j/4==k?white:red)*(1-.42*b);
  for(int i=0;i<4;i++){
   float l=i*.032;
   line(tr(r,l),tr(r,l+.032),2,c);
   if(j/4<=k)line(tr(r+52,l),tr(r+52,l+.03),7,c);
   line(tr(r+9,l),tr(r+(i==0?25:15),l),1.6,c);
  }
 }
 for(int i=0;i<170;i++){
  float angle=i*23.43,l=frac(rnd(i)+beat*(.21+.13*rnd(i+33)));
  P h=pol(1,angle),u=o+h*(195+1030*l);
  if(i%3==0||k<3)line(u,u+h*(14+60*l),1.4,red*(1-.64*l));
  else{
   float z=(6+42*rnd(i+749))*(l+.1)*br;
   P e=pol(z,angle+(t-147.49)*rnd(i+222)*5);
   P b=e.rot(1.57)*(.32*sin(t*4+i));
   quad(u-e,u+b,u+e*.58,u-e,(i%5?red:white)*.76);
   line(u-e,u+b,1.3,white*.76);
  }
 }
 int lettering=v.size();float z=(mirror?(k==9?303:k==11?297:255):192+p*117)+attack*26;
 float y=mirror?(k==10?719:833):545+z*.33;
 if(!mirror&&k>=4){
  for(int j:{-1,1})txt("EXECUTION",{960,545+z*.33f+j*z*.87f},2,z,red*(.19+.18*f),.5,3);
 }
 // Each letter is a separate body. The final downbeat releases the word.
 float fly=k==11?ease((t-158.482)*4.12):k==18?ease((f-.53)*2.15):0;
 S s="EXECUTION";float x=960-width(s,2,z,3)*.5;
 for(int j=0;j<9;j++){
  S letter=s.substr(j,1);
  float w=width(letter,2,z);
  float d=(rnd(k*108+j)-.5)*br;
  P pt{x+w*.5f,y+(attack*96+24)*d};
  if(k==9&&j==5)pt=pt+P{12,-8}*ease((t-156.63)*18);
  pt=pt+P{(j-4)*139*fly,(d*1600-476+fly*1143)*fly};
  if(k==9||k==10){
   float dir=k==9?1:-1;
   pt.y+=dir*((j-4)*16+54*d);
   pt.x+=dir*(j-4)*7;
  }
  if(k==11){
   float u=ease((t-158.016)*2.4);
   pt.y+=(j-4)*u*19;
   P a=pt+P{-w*.56f,-z*.91f}.rot(d*fly*3),b=pt+P{w*.56f,-z*.68f}.rot(d*fly*3),h=pt+P{w*.32f,26};
   quad(a,b,h,a,Col(0x060309)*(.76*u));line(a,b,2,ice*u);line(b,h,2,red*u);
  }
  float spin=(k==11?.15*ease((t-158.016)*2.4):0)+(.14*attack+fly*3.1)*d+(k==9?.084:k==10?-.084:0);
  txt(letter,pt+P{-8*br,5},2,z,red*br,.5,0,1,spin);
  txt(letter,pt,2,z,white,.5,0,1,spin);
  x+=w+3;
 }
 int plateBegin=v.size();if(mirror){
  for(int beatNo=0;beatNo<8;beatNo++)planes({1062,294},t-155.25f-.46154f*beatNo,2+beatNo*2+(beatNo>4?6:0),zoomPlate,true);
  int n=lround(t*60)+300;
  float grow=pop((n-9614)/20.f),branch=pop((n-9642)/20.f),shift=ease((n-9670)/15.f);
  float rot=ease((n-9726)/36.f),turn=cos(rot*3.14159);
  float detach=ease((n-9781)/35.f);
  P o{1080,342},a=o,b{1439,523},c{1178,772};
  if(branch>0)quad(a,b,c,a,ink*(.19*branch+.80*rot));
  P h=o+P{26*shift+436*detach,-14*shift+510*detach*detach};
  auto move=[&](P p){P q=p-o;return h+P{q.x*turn,q.y}.rot(-.17*rot+detach*1.8);};
  if(shift>0){
   float z=zoomPlate;
   auto uv=[&](P pt){return P{.55+(pt.x-1056)/(1920*z),.284+(pt.y-306.72)/(1080*z)};};
   P delta{12*ease((n-9696)/4.f),0};
   if(turn>0){
    V l{h,uv(a+delta),white,4},m{move(b),uv(b+delta),white,4},r{move(c),uv(c+delta),white,4};v.insert(v.end(),{l,m,r});
   }else quad(h,move(b),move(c),h,white*.68,37);
  }
  line(h,h+(move(c)-h)*grow,4,white*grow);
  line(h,h+(move(b)-h)*branch,3,ice*branch);line(move(b),move(b)+(move(c)-move(b))*branch,3,white*branch);
  star(h,34*grow,red);
  if(n>=9753&&n<9777){
   float q=(n-9753)/24.f;P p{2010-490*sin(q*3.14),1130*q};
   quad(p,p+P{175,-244},p+P{273,138},p,ice*.55);
  }
 }
 if(k==11&&t>158.48){
   float u=ease((t-158.48)*4);
   arc(P{719,776}+P{-84,177}*u,102*(1-u)+12,red,4,-2.4,2.5);
  }
  if(mirror)rotate(v.begin()+lettering,v.begin()+plateBegin,v.end());
 if(mirror)rect(0,0,1920,198,ink*.86,7);
 txt("while (you.offline)",{99,112},0,29,white,0,1);
 txt(k<12?"RETRY  /  "+num(k+1):"FATAL  /  00",{1820,112},0,29,mirror?white:red,1,2);
 txt("world.execute(me);",{960,992},0,32,white,.5,2);
 bars(95,977,298,red,100);bars(1524,977,298,red,100);
 glitch=mirror?.047*hit:(.26+.54*p)*attack+br*(.058+.105*hit)+.4*fly;
}
