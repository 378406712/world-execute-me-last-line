// The last refrain repairs the shattered keyboard, turns the wave into
// a heart and lifts the staff into the ribs of a rotating cage.
void listen(float f){
 float z=1.16+.14*ease(f);
 art(3,z,.64,.134,.91);
 rect(0,0,1220,1080,ink*.94,10);
 P o{465,414};
 float heal=ease(f*2.4);
 Col soft=0xb4e6ff;
 for(int j=0;j<28;j++){
  float b=pop(f*3.65-rnd(j+41)*.91),v=(j-13.5)/14;
  float theta=v*1.18;
  float amp=spec[5+j]*.88,lit=pow(.5+.5*cos(2.2*j-5*beat),8);
  P d=pol(1,1.57-theta+(1-b)*j);
  P p=o+pol(510*(1-b),j*2.41)+d*(256+14*lit);
  P h=d.rot(1.57)*12.8;
  P l=d*(72+36*amp);
  if(j==2&&b>.8){lit=0;amp=0;l=d*72;}Col ivory=j==2?Col(0x322d45):lit>.42?soft:white;
  quad(p-h,p+h,p+h+l,p-h+l,(b<.8?red:ivory)*(.84+.16*lit));
  if(j%7!=2&&j%7!=6){
   P k=p-h;
   quad(k-h*.69,k+h*.69,k+h*.69+l*.61,k-h*.69+l*.61,0x09061a);
  }
  if(lit>.28)glow(p,87,soft*(lit*.8));
  if(j%3==0)dot(p+l+d*14,3,soft);
 }
 float a=1-ease((f-.81)*5.26);
 for(int j=0;j<3;j++){
  float r=190+j*22;arc(o,r,soft*.54,1.3,1.57+1.25+j*.25,3.78);
  star(o+pol(r,2.86+frac(beat*.25+j*.33)*3.65),11+hit*9,white);
 }
 for(int k=-50;k<51;k++){
  float x=k/50.f,b=spec[abs(k)*37%46];
  float y=32+44*heal*b;
  P q=o+P{x*302,-210-70*(1-x*x)};
  line(q,q-P{0,y*pow(1-abs(x),.5)},2.6,soft*.8);
 }
 int n=idx-116;
 S words[]={"listen","remember","let go"};
 float u=phase(idx,idx+1);
 txt("0"+to_string(n+1)+"   /   03",o-P{0,69},0,23,soft,.5,4);
 txt(words[n],o+P{0,24},8,n==1?92:105,white,.5,0,pop(u*3));
 for(int j=0;j<3;j++){
  P p=o+P{(j-1)*86,78};
  line(p-P{35,0},p+P{35,0},1.2,white*.4);
  line(p-P{35,0},p+P{-35+70*(j<n?1:j==n?u:0),0},3,soft);
 }
 auto send=[&](float v){return bezier(o+P{0,127},{754,877},{858,435},{1139,322},v);};
 if(f>.47){
  float b=ease((f-.47)*1.94);
  comet(send,b,.41,soft,4);paper(send(b),51+19*b,-.28,t*8,1,0xa7e4ff);
 }
 dust(.32);
}
void answer(float f){
 float z=1.51-.44*ease(f);
 art(16,z,.077,.34,.94);rect(0,0,1030,1080,ink*.94,10);
 P hand{1920*(.077+.43*z),1080*(.34+.18*z)},reply{409,470};
 auto link=[&](float u){return bezier(hand,hand+P{-360,-361},reply+P{410,280},reply,u);};
 float p=ease((f-.22)*2.05);
 for(int j=0;j<3;j++){
  float r=frac(f*2.2+j*.333);
  arc(hand,36+r*189,gold*(1-r),2,-.35,tau,.37,-.16);
 }
 glow(hand,215,gold*(.56+.42*hit));star(hand,33+hit*22,white);
 bubble({666,262},"爱是什么？",f*4,false);
 knot({140,470},31,white);
 if(f<.70)typing({278,472},white);
 else bubble({214,477},"我等你。",(f-.70)*8,true);
 if(f>.21&&f<.83){
  float a=1-ease((p-.83)*5.9);
  comet(link,p,.47,gold,4);
  alpha=a;paper(link(p),64+36*sin(3.14*p),.17*sin(p*6),t*9,1,0xffce94,true);alpha=1;
  fountain(reply,(f-.67)*6,235,gold,74);
 }
 float morph=ease((f-.60)*3.26);
 for(int i=0;i<110;i++){
  float x=i/109.f;
  P h=P{102+x*653,656};
  P b=P{428,639}+heart(x*tau,64);
  P q=h*(1-morph)+b*morph;
  float r=(.2+spec[i%46])*37*(1-morph)*sin(x*3.14)+2;
  line(q-P{0,r},q+P{0,r},2.8,i/110.f<=f?gold:white*.62);
  if(i%8==0)dot(q,2+hit*3,white);
 }
}
void equation(float f){
 P o{960,411};
 sky(Col(0x6048cf),o);
 float morph=ease((f-.08)*2.3);
 // Sweep a rotating stack of heart curves, threading one melody through it.
 for(int i=-6;i<=6;i++){
  P start{o.x+57*i,98};line(start,start+P{0,655},1,white*.114);
  start={618,o.y+54*i};line(start,start+P{684,0},1,white*.114);
 }
 txt("(x² + y² - 1)³",{322,420},1,67,white,.5,0,pop(f*4));
 txt("=  x² y³",{1592,420},1,67,white,.5,0,pop((f-.33)*5));
 for(int j=-15;j<=15;j++){
  float d=j/15.f,sw=.46*sin(6.28*f)*morph;
  float zoom=sqrt(1-d*d*.89);
  auto curve=[&](float x){
   float a=x*tau;
   P h=heart(a,274*zoom+15*hit);
   float depth=d*134+17*sin(a*4+t*4);
   P v=P{h.x*cos(sw)-depth*sin(sw),h.y+depth*.27f};
   P wave{(x-.5)*826,57*sin(a*3+t*5)+45*d};
   return o+wave*(1-morph)+v*morph;
  };
  P b=curve(0);
  for(int i=1;i<=160;i++){
   float x=i/160.f;P q=curve(x);
   float light=pow(.5+.5*cos(tau*(x-1.8*f-d*.19)),9);
   Col c=j==0?white:j<0?ice:pink;
   line(b,q,j==0?3:1.24,c*(j==0?1:.24+.57*light));
   if(i%16==0&&j%5==0)dot(q,2.2+light*4,c);
   b=q;
  }
  if(j%7==0)star(curve(frac(f*1.8+d*.22)),12+15*hit,white);
  if(!j)paper(curve(frac(f*1.8)),41,.19,t*10,1,0xffd5aa);
 }
 arc(o,357,white*.43,1.2,-1.57,tau*f);
 if(f>.8)fountain(o,(f-.8)*5,940,0xff99c6,139);
}
void cage(float f){
 float z=1.15-.14*ease(f);
 art(7,z,.32,.26,.88);dust(.47);
 P o{754,397};
 float shut=ease((f-.32)*2.58);
 float d=1-ease((f-.85)*6.7);
 auto shell=[&](float angle,float u){
  float r=(435+81*(1-shut))*sqrt(max(0.f,1-pow(max(0.f,1-u*2.25f),2.f)));
  return o+P{r*cos(angle),-315+760*u+sin(angle)*r*.23f};
 };
 for(int j=0;j<19;j++){
  float a=j*tau/19+t*.71;
  float q=sin(a);
  float h=ease(f*3.3-.47*rnd(j));
  float depth=q>0?1:.32;
  if(q>0&&cos(a)>.1)h*=shut;
  Col c=q>0?Col(0xffafbe):ice;
  P prev=shell(a,0);
  for(int l=1;l<=48;l++){
   P b=shell(a,h*l/48);
   line(prev,b,1.9,c*(.85*depth*d));prev=b;
  }
  star(prev,11*depth*d,white);
 }
 for(int j=0;j<5;j++){
  float y=200+j*19;
  arc(o+P{0,y},435,Col(0xff859e)*(.9*d),1.6,.07,tau*ease(f*2.33),.224);
  float angle=.62*j+t*.9;
  note(o+P{435*cos(angle),y+97*sin(angle)},1.08,-.22,white*d,j%2);
 }
 arc(o-P{0,341},27,gold,3);
 auto freePath=[&](float u){return bezier({703,536},{975,274},{1304,750},{2060,-39},u);};
 float flight=ease(f*1.78);
 comet(freePath,flight,.42,gold,4);
 paper(freePath(flight),119-55*flight,-.16-.31*flight,t*9,1,gold);
 if(f>.38)fountain({1178,398},(f-.38)*2.6,389,0xffb7b8,75);
}
void love(){
 if(idx<119)listen(phase(116,119));
 else if(idx<122)answer(phase(119,122));
 else if(idx<124)equation(phase(122,124));
 else cage(phase(124,127));
 if(caps[idx].key){
  rect(0,522,1920,558,ink*.94,8);
  float u=phase(idx,idx+1);
  txt("LOVE",{960,863+28*(1-pop(u*4))},5,224,white,.5,35+u*74);
  txt(caps[idx].zh,{960,972},4,44,white,.5,6);
 }else caption();
}
void farewell(float a){
 float f=ease(a/7.95);
 float z=1.28-.28*f;
 art(31,z,.29,.25,1-.21*ease((a-4.7)*.4));
 auto pt=[&](P q){return q*(2.5*z)+P{557,270}*(1-z);};
 P hand=pt({531,229}),far=pt({694,137});
 float leave=ease((a-3.33)/3.85);
 dust(.53,white,.57);
 // Echo the cage as a staff. The five strands recoil and the heart
 // unwinds from the hand back into a single message.
 for(int j=0;j<5;j++){
  P prev;
  float wave=spec[9+j]*21;
  for(int i=0;i<=166;i++){
   float u=i/166.f,theta=u*tau;
   float g=ease((a-.16)*.61-.42*u+.065*j);
   P rail{u*2000-40,415+228*sin(5*u+a*.7)+j*22+wave};
   P loop=hand+P{32,-197}+heart(theta,(167+9*j+hit*8)*(1-.78*leave));
   P p=rail*(1-g)+loop*g;
   if(i)line(prev,p,1.6,(j%2?white:gold)*((.26+.55*g)*(1-leave)*(.9+.1*sin(theta*9+a*4))));
   if(i%19==0&&j==2)star(p,(8+12*hit)*(1-leave),white);
   prev=p;
  }
 }
 auto path=[&](float u){
  return bezier(hand,hand+P{-416,-314},far+P{-245,-197},far,u);
 };
 float u=ease((a-.71)/2.78);
 comet(path,u,.35,0xffd498,4.1);
 if(a<3.56){
  alpha=pop((a-.49)*2)*(1-ease((a-3.04)*2));
  paper(path(u),74+41*sin(u*3.14),-.32+.37*u,t*7,1,gold);
  alpha=1;
 }
 glow(hand,303,gold*(.28+.41*hit));
 if(a<3.6){
  rect(0,490,1920,590,ink*.94,8);
  for(int i=0;i<4;i++){
   float q=ease((a-.115*i)*1.3),v=ease((a-2.97)*1.63);
   P h{960+(i-1.5)*(203+18*q),867+160*(1-q)};
   float s=1-v;
   txt(S("LOVE").substr(i,1),h*s+hand*v,5,197*(1-.7*v),white*(q*s),.5,0,1,(i-1.5)*v);
  }
  txt("爱里",{960,971},4,48,white*(1-ease((a-3.03)*1.64)),.5,11);
 }else{
  rect(795,151,1125,866,ink*.85,16, {1,0},{0,1});
  glow({1464,652},671,ink*.94);
  float s=pop((a-3.6)*1.68);
  P start=far+P{-3,24};
  auto inkPath=[&](float u){return bezier(start,start+P{111,149},{1182,259},{1150,549},u);};
  comet(inkPath,s,.68,gold,3.6);
  txt("一路向北 / GPT-6.3-Astra",{1436,477},0,27,gold,.5,2,s);
  txt("最后一行，留给你。",{1410,590},4,53,white,.5,2,pop((a-3.94)*.64));
  float typed=sat((a-4.92)*.72);
  S code="you.setFree();";
  float w=width(code,1,69,2);
  int n=min(int(code.size()),int(typed*code.size()));
  P p{1426-w*.5,695};
  S sub=code.substr(0,n);txt(sub,p,1,69,white,0,2);
  P pen=p+P{width(sub,1,69,2)+12,-20};
  if(typed<1){line(pen-P{0,34},pen+P{0,23},3,ice);star(pen,13,white);}
  if(typed>=1){
   float b=ease((a-6.31)*.72);
   auto escape=[&](float x){return bezier(pen,{1700,328},{1089,321},{787,-144},x);};
   comet(escape,b,.44,gold,5);
   paper(escape(b),49+69*b,.58,t*9,1,gold,true);
   fountain(pen,b*1.46,490,gold,84);
  }
 }
 opacity=1-ease((a-7.16)*1.3);
}
void moon(float s){
 float z=1.07-.07*ease(s);
 art(20,z,.73,.24,.98);
 auto pt=[&](P q){return q*(2.5*z)+P{1402,259}*(1-z);};
 P hand=pt({514,202}),moon=pt({687,47});
 // Match the painted thread with two cubic segments. Light follows its knots.
 auto silk=[&](float u){
  if(u<.5)return bezier(pt({-8,287}),pt({124,221}),pt({108,375}),pt({262,284}),u*2);
  return bezier(pt({262,284}),pt({397,171}),pt({414,313}),hand,2*u-1);
 };
 for(int j=0;j<4;j++){
  float u=frac(s*1.8+.25*j);
  arc(pt({539,336}),251+360*u,white*(.52*(1-u)),1.8,0,tau,.113);
 }
 for(int j=0;j<88;j++){
  float x=frac(rnd(j+31)+s*(.29+.1*rnd(j+11)));
  P m{2011-2259*x,1030*rnd(159+j)+157*s+sin(j+x*9)*66};
  P u=pol(5+16*rnd(j+43),3.3*x+j),v=u.rot(1.57)*(.34*cos(j+t*2));
  quad(m-u,m+v,m+u*.7,m-v,(j%4?Col(0xffcceb):white)*.67);
 }
 mono=.32*ease(s);
 rect(0,0,1270,1080,ink*.87,10);
 dust(.34,white,.32);
 float p=ease(s*1.82);
 P prev;
 for(int j=0;j<=150;j++){
  P q=silk(j/150.f);
  if(j)line(prev,q,2,Col(0xff5572)*.63);
  prev=q;
 }
 comet(silk,p,.33,red,4);star(silk(p),27,white);
 auto ascension=[&](float f){return bezier(hand,hand+P{-423,-337},moon+P{-134,277},moon,f);};
 if(s>.46){
  float u=ease((s-.46)*2.44);
  comet(ascension,u,.49,0xffdda1,4.4);
  alpha=pop((s-.46)*12)*(1-ease((u-.82)*5.6));
  paper(ascension(u),69-48*u,-.52,t*8,1,gold);
  alpha=1;
  glow(moon,267,gold*(.3+.6*u));
  if(u>.87)fountain(moon,(u-.87)*6,385,gold,105);
 }
 P l{136,381};
 float reveal=pop(s*3);
 txt("world.",l,1,89,white,0,-1,sat(reveal*3));
 P word=l+P{width("world.",1,89,-1)-1,0};
 txt("execute",word,1,89,Col(0xffdfaa),0,-1,sat((reveal-.30)*2.6));
 txt("(me);",word+P{width("execute",1,89,-1)-1,0},1,89,white,0,-1,sat((reveal-.67)*3.04));
 line(l+P{4,44},l+P{4+690*pop(s*2.2),44},1.6,gold);
 star(l+P{4+690*pop(s*2.2),44},11,gold);
 S credits[]={"MUSIC   /   MILI","一路向北 / GPT-6.3-Astra   /   UNOFFICIAL FAN MV","TIMING   /   NYANKOMINT","AI-ASSISTED ART & ANIMATION"};
 for(int i=0;i<4;i++){
  float a=pop((s-.08-.061*i)*4.4);
  txt(credits[i],{144,511+i*63+17*(1-a)},0,i?23:28,(i?white:ice)*a,0,1.5,a);
 }
 opacity=pop(s*8)*(1-ease((t-204.6)*.97));
}
void finale(){
 float a=since(127);
 if(a<7.95){farewell(a);return;}
 if(t<205.64){moon((a-7.95)/6.5);return;}
 float s=t-205.64;
 float shrink=ease((s-.59)*1.16);
 if(s<1.61){
  float r=156*(1-shrink);
  arc(C,r,red,7,-1.27,5.68);line(C-P{0,199*(1-shrink)},C-P{0,26*(1-shrink)},9,white);
  glow(C,440*(1-shrink),pink*.55);
  for(int j=0;j<280;j++){
   float u=1-ease((s-rnd(j)*.48)*1.07);
   float theta=j*2.4+s*1.36;
   P m=C+pol(r+u*u*(70+930*rnd(j+89)),theta);
   rect(m.x,m.y,3+4*u,3+4*u,(j%4?red:ice)*u);
  }
  txt("EXECUTION",{960,820},2,82,white,.5,7);
  opacity=1-ease((s-.81)*1.33);
 }else{
  S text="> execution complete.";
  int n=min(int(text.size()),int(17*(s-1.61)));
  P p{960-width(text,0,41,1)*.5,552};
  txt(text.substr(0,n),p,0,41,white,0,1);
  if(n<text.size()||frac(s*1.6)<.62)rect(p.x+width(text.substr(0,n),0,41,1)+8,519,17,36,ice);
  opacity=1-ease((t-209.83)*.7);
 }
}
