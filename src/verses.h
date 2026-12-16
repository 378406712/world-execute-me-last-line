void formula(){
 int m=(idx-12)/3;float f=phase(12+m*3,15+m*3),s=ease((f-.29)*2.6);
 Col col=m%2?ice:pink;
 P o{m==0?1260.f:585.f,452};
 if(m==0){
  sky(col,o);
  float v=ease((f-.49)*3.7);
  for(int j=0;j<3;j++){
   P a=pol(412,t*.35+j*tau/3);line(o-a,o+a,1.4,white*.38);
   txt(S(1,'X'+j),o+a,0,22,white);
  }
  P p[27];
  P nodes[]={{-1,-.3},{-.35,0},{-.36,-.82},{.08,.02},{.25,.08},{.76,-.43},{1,-.34},{.25,.08},{-.06,.21},{-.53,.36},{-.35,0},{-1,-.3},{.08,.02},{-.53,.36}};
  for(int i=0;i<27;i++){
   P u=P{float(i%3-1),float(i/9-1)}.rot(t*.86);P z=P{u.y,float(i/3%3-1)}.rot(t*.39);
   P q=o+P{u.x,z.y}*(167+z.x*24)+pol(390*(1-pop(f*3)),i*39.f);
   P a=nodes[i/2],b=nodes[(i/2+1)%14];P end=o+P{0,76}+((a+b)*.5*(i%2)+a*(1-i%2)).rot(-.21)*392;
   p[i]=q*(1-v)+end*v;
   for(int d:{1,3,9})if(i/d%3)line(p[i-d],p[i],1.7,white*(pop(f*3)*.76*(1-v)));
   if(i)line(p[i-1],p[i],2.5,ice*v);
   dot(p[i],6+4*spec[i],col);star(p[i],11+13*spec[i],white);
   if(i%6==0&&v<.5)txt("P"+num(i),p[i]+P{17,-12},0,19,white);
  }
  cursor(p[8]);
  txt("P (x, y, z)",{127,439},1,125,white,0,0,pop(f*4));
  for(int i=0;i<3;i++){
   float x=138+153*i;line({x,531},{x+137,531},2,pink);
   txt(num((i+1),1)+"D",{x,597},0,38,white,0,2,pop(f*4-i*.51));
  }
  txt("const P = [x, y, z]",{132,669},0,30,col,0,0,pop(f*2));
 }else if(m==1){
  art(12,1.06+.08*f,.84,.23,.81);
  rect(0,0,1130,1080,ink*.89,10);
  float r=242;float a=tau*ease(f*1.67)-M_PI/2;
  float unfold=ease((f-.52)*3.4);
  o={553,421};
  ticks(o,269,ice*.74,90,1,t*.31);arc(o,r,white*.55,1);
  P last;
  for(int i=0;i<=240;i++){
   float h=i/240.f,theta=-M_PI/2+h*(a+M_PI/2);
   P p=(o+pol(r,theta))*(1-unfold)+P{186+tau*r*h,733}*unfold;
   if(i)line(last,p,4,ice);
   if(i%10==0)dot(p,4+hit*4,white);
   last=p;
  }
  if(unfold>.01)crane({339,663},110*unfold,ice,0);star(last,24,white);cursor(last);
  line(o,o+pol(r,a),3,pink);star(o,39,white);
  txt("2πr",{553,528},1,86,white);
  txt("C = 2 · πr",{961,685},1,64,white*unfold);
  for(int j:{-1,1})line({946+j*r*M_PI,715},{946+j*r*M_PI,751},2,pink*unfold);
 }else if(m==2){
  sky(blue,C);
  float ph=-f*6;
  auto wave=[&](float x,float z){float b=ease(f*5);return P{x,733*(1-b)+b*(477-(134+z*.22)*sin((x-960)*.008+ph+z*.003)+z)};};
  for(int j=0;j<20;j++){
   float z=j*8;
   for(int i=0;i<240;i++){
    float x=i*8.f;P p=wave(x,z);line(p,wave(x+8,z),j?1.3:4,j?blue*(.71-j*.028):white);
    if(i%6==0&&j)line(p,wave(x,z-8),1,ice*.27);
   }
  }
  float x=339+1171*f;P h=wave(x,0);float k=-1.072*cos((x-960)*.008+ph);P dir{198,198*k};
  line(h-dir,h+dir,4,pink);star(h,38,white);
  crane(h-P{0,70},110,ice,atan(k)*.68*ease(f*5));
  cursor(h+P{3,5});
  txt("y = sin x",{124,228},1,94,white,0);
  txt("dy/dx = cos(x)",{1806,203},0,33,ice,1);
  for(int i=0;i<44;i++){P p=wave(i*45,167);line(p,p+P{0,87*spec[i]},2,pink*.64);}
 }else{
  sky(blue,C);
  float u=ease((f-.66)*3);
  auto loop=[&](float a,float j){return P{960+(536+j)*cos(a),432+(232-.28*j)*sin(2*a+j*.001)}.rot(0);};
  for(int j=-8;j<=8;j++){
   P last;for(int i=0;i<=300;i++){
    float a=i*tau/300+t*1.8;P p=loop(a,7*j);
    if(i)line(last,p,j==0?4:1.4,(j%2?ice:white)*((i/300.f)*.86+.1));
    if(i%20==0)star(p,3+7*spec[i%48],ice*.63);
    last=p;
   }
  }
  for(int j:{-1,1}){
   float x=960+j*(770-178*s);line({x,160},{x,717},3,pink);
   txt(j<0?"-∞":"+∞",{x+j*130,460},1,62,white);
  }
  P q=loop(t*1.8f,0)*(1-u)+P{1552,432}*u;
  star(q,36,ice);cursor(q);
  txt("lim  f(x) = you",{960,196},1,71,white,.5,1,pop(f*2));
 }
 caption();
}
void current(float f,float sw){
 sky(ice);
 for(int i=0;i<40;i++){
  float x=65+i*45;float p=.5+.5*sin(beat*3.14+i*.55);
  float a=(1-sw)*p+sw*(.67+.25*spec[i]);
  rect(x,597,42,161,white*(.09+.63*a));
  if(i%7!=2&&i%7!=6)rect(x+32,597,24,90,ink);
  glow({x+22,610},86,ice*(a*.68));
 }
 for(int j=0;j<12;j++){
  P b;
  for(int i=0;i<=320;i++){
   float x=i*6;P p{x,380+(145+sin(t*2)*29)*sin(i*.081-t*6+j*.075)*(1-sw)+j*4-22};
   if(i)line(b,p,j==0?4:1,j==0?white:ice*(.08+j*.045));b=p;
  }
 }
 for(int j=0;j<13;j++){
  float x=1920*frac(.079*j+.10*sin(beat*3.14)*(1-sw)+sw*(f-.67)*.97);
  P p{x,358+(145+sin(t*2)*29)*sin(x*.0135-t*6)*(1-sw)};
  glow(p,64,pink*.9);dot(p,8,white);star(p,22,white);
  float dx=14*((1-sw)*cos(beat*3.14)+sw);
  for(int d:{-1,1})line(p+P{dx,0},p+P{0,d*12.f},2,pink);
  float y=610;line(p,{x,y},1,ice*.37);
 }
 txt(sw<.5?"ALTERNATING CURRENT":"DIRECT CURRENT",{1785,154},0,29,white,1,4);
}
void history(float f,float sw){
 sky(blue);
 for(int z=0;z<2;z++)for(int i=-3;i<53;i++){
  float x=i*45+frac(f*(z+1)*6)*45;
  float h=(96+369*rnd(i-int(f*(z+1)*6)+30*z))*(1-sw*.94);
  rect(x,748-h,44,h,Col(z?0x161a32:0x252343));
  line({x,748-h},{x+42,748-h},1,ice*.63);
  for(int j=0;j<h/24;j++)if(rnd(i*89+j)>.41)rect(x+9,751-h+j*22,8,11,ice*.41);
 }
 for(int d:{-1,1}){
  float x=960+670*d,y=737-351*sw;
  for(int j=-2;j<=2;j++){
   float a=x+j*84;
   rect(a-20,y,40,750-y,Col(0xa68ba6)*sw);rect(a-29,y,58,19,gold*sw);
   for(int k=0;k<4;k++)line({a-14+k*9,y+20},{a-14+k*9,748},2,gold*sw);
  }
  quad({x-248,y},{x,y-121},{x+248,y},{x,y-19},gold*sw);
  line({x-218,y},{x+218,y},11,gold*sw);
 }
 float th=-tau*f*1.4;P o{960,427};
 dot(o,328,ink*.94);ticks(o,304,white*.94,60,1.6,th);arc(o,296,ice);arc(o,351,pink*.66);
 for(int i=1;i<=12;i++)txt(num(i),o+pol(246,th+i*tau/12-M_PI/2)+P{0,13},3,41);
 line(o,o+pol(208,-t*4),3,pink);line(o,o+pol(150,-f*4),4,white);
 star(o,28,ice);int year=2026-round(3039*ease(f));if(year==0)year=-1;
 txt(num(abs(year),4),{1572,195},3,121,white,.5,3);
 txt(year>0?"A.D.":"B.C.",{1572,242},0,26,year>0?ice:gold,.5,4);
}
