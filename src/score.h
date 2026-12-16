// Note heads, beams and tails share the tangent of a curved staff.
void cursor(P,Col,float);
void note(P o,float r,float a,Col c,bool pair){
 auto at=[&](float x,float y){return o+P{x,y}.rot(a)*r;};
 auto head=[&](float x,float y){
  P h=at(x,y);
  P dx=pol(10*r,a-.42),dy=pol(6.9*r,a+1.15);
  quad(h-dx-dy,h+dx-dy,h+dx+dy,h-dx+dy,c,2,{-1,-1},{1,1});
  line(at(x+8,y-1),at(x+8,y-39),2*r,c);
 };
 glow(o,48*r,c*.31);head(0,0);
 if(pair){head(35,-8);line(at(8,-37),at(43,-45),6*r,c);}
 else{
  P b=at(8,-39);
  for(int j=1;j<=12;j++){
   float f=j/12.f;
   P q=at(8+10*sin(f*2.25),-39+23*f);line(b,q,(3.6-2.4*f)*r,c);b=q;
  }
 }
}
// The beam, neck, head and splinters part company after the crash.
void dissonance(P p,float r,float tilt,Col color,bool pair,float fracture,int seed){
 float d=fracture;
 auto at=[&](float x,float y){return p+P{x,y}.rot(tilt)*r;};
 auto head=[&](float x,float y){
  P mid=at(x,y);
  for(int j=0;j<7;j++){
   float theta=j*tau/7;
   auto ring=[&](float a){return P{11*cos(a),7*sin(a)}.rot(tilt-.37)*r;};
   P m=mid+ring(theta+.45)*(d*(.24+.77*rnd(seed+j)));
   quad(m,m+ring(theta),m+ring(theta+.91),m,j%3?color:white*.78);
  }
  P b=at(x+8,y-2),e=at(x+9,y-19);
  line(b,e,2.9*r,color);
  P q=at(x+8+6*d,y-21-d*3);
  line(q,at(x+9+11*d,y-40),2.1*r,color);
  line(e,e+pol(7*r,tilt+.8),1.4*r,red);
 };
 glow(p,64*r,red*.47);head(0,0);
 if(pair){
  head(39+11*d,-7-10*d);
  line(at(9+11*d,-40),at(24+6*d,-44-d*5),5*r,color);
  line(at(28+11*d,-49-d*5),at(48+22*d,-47-10*d),4*r,red);
 }else{
  line(at(9+11*d,-40),at(19+14*d,-29),4*r,color);
  line(at(20+17*d,-26),at(16+15*d,-19),2*r,red);
 }
 for(int j=0;j<9;j++){
  float a=rnd(seed+21*j)*tau;
  P m=at(9,-16)+pol((13+(18+35*d)*rnd(7*j+seed))*r,a);
  P e=pol((2+5*d)*r,a+t*1.45);
  quad(m-e,m+e.rot(1.43)*.45,m+e,m-e,(j%4?red:white)*(.25+.64*d));
 }
}
void score(int id,P at,float scale,float brightness){
 int dir=-1;P left,right;
 // Endpoints are measured on the visible key tops in the source's local space.
 switch(id){
  case 1:left={87,540};right={138,464};break;
  case 3:left={435,625};right={471,560};break;
  case 4:left={308,336};right={330,285};break;
  case 5:left={451,239};right={483,249};dir=1;break;
  case 7:left={265,198};right={301,203};break;
  case 8:left={226,585};right={239,548};break;
  case 9:left={305,215};right={360,186};break;
  default:return;
 }
 bool broken=idx>=85&&idx<119;
 if(idx>=70&&idx<83)return;
 float prev=alpha;
 alpha*=min(1.f,brightness*1.17f);
 Col silk=broken?0xff6b85:0xdbcfff,accent=broken?red:ice;

 // Draw the floating stave on the empty side of the shot.
 auto staff=[&](float u,float pitch){
  float x=dir<0?790-u*900:1165+u*870;
  if(broken)x+=7*sin(28*u+pitch+t*6);
  float bias=(id==3||id==1)?-60:0;
  float y=447+bias-242*u+107*sin(4.8*u+.85*t)+pitch*(.75+.32*u);
  return P{x,y};
 };
 if(idx<116){
  for(int j=-2;j<=2;j++){
   P b=staff(0,j*22);
   for(int l=1;l<=120;l++){
    float u=l/120.f;P p=staff(u,j*22);
    float split=frac(u*5.6+t*.19+sin(j+1)*.4);
    if(!broken||split>.11)line(b,p,broken?1.75:1.1,silk*(.69*ease(u*3)));
    if(broken&&split<.055)line(b+P{4,-8},p+P{11,-11},1.7,red*.73);
    b=p;
   }
  }
  
  for(int j=0;j<12;j++){
   float u=frac((j+beat*.82f)/12);
   int n=(j+12-int(floor((j+beat*.82)/12))*12+2400)%48;
   float pitch=11*(int(rnd(n+519)*10)-4);
   P h=staff(u,pitch);P d=staff(u+.01,pitch)-h;
   float rr=spec[n%32+7];
   if(broken){
    float split=.22+.77*ease(u*2.4)+.12*hit;
    float save=alpha;alpha*=ease(u*5)*(.76+.21*rr);
    dissonance(h,.97+.49*u+.22*rr,atan(d.y/d.x)+.22*sin(j+t),j%3?Col(0xff445c):Col(0xffafad),j%4==2,split,n);
    alpha=save;
   }else note(h,.83+.59*u+.24*rr,atan(d.y/d.x),((j%3)?white:silk)*(ease(u*4)*(.63+.33*rr)),j%4==2);
  }
  // The pointer lands on a note on alternate beats.
  int step=floor(beat*.5);
  float a=frac(beat*.5);
  int j=(1200+int(5.8+1.45*sin(step*2.5))-int(step*1.64))%12;
  float u=frac((j+beat*.82f)/12);
  
  int n=(j+12-int(floor((j+beat*.82)/12))*12+2400)%48;
  P p=staff(u,11*(int(rnd(n+519)*10)-4));
  if(idx<70){
   cursor(p+P{85,-83}*(1-pop(a*2)),accent*(ease(a*7)*(1-ease((a-.75)*4))),.7);
   float e=sat((a-.33)*1.6);
   if(e>0){
    arc(p,16+90*e,accent*(1-e),2);
    for(int k=0;k<7;k++)dot(p+pol(83*e,k*tau/7),4,ice*(1-e));
   }
  }
 }
 if((at.y+scale*min(left.y,right.y))<945){
  float sa=frac(beat*2);
  int k=int(floor(beat*2));
  for(int i=0;i<6;i++){
   float f=(sa+i)/6;
   int seed=k-i+100;
   float u=round(rnd(seed)*6)/6.f;
   float pitch=2*u-1;
   P pos=at+(left*(1-u)+right*u)*scale;
   if(pos.y>965||pos.y<0||pos.x<0||pos.x>1920)continue;
   float visible=ease((965-pos.y)/130);
   float savedAlpha=alpha;alpha*=visible;
   float strength=spectrum[clamp(int(((k-i)*30/130+.174)*60),0,12715)][11+seed%20];
   float e=ease(f*2);
   P end=staff(.51+.28*pitch,pitch*48);
   P pt=pos*(1-e)+end*e+P{dir*105*sin(f*tau),-125*sin(f*M_PI)};
   if(i==0){
    float theta=atan2(right.y-left.y,right.x-left.x);
    float pulse=exp(-sa*4);
    P axis=pol(6,theta),across=pol(26,theta+1.24);
    quad(pos-axis-across,pos+axis-across,pos+axis+across,pos-axis+across,accent*(.86*pulse));
    glow(pos,143,accent*(.95*pulse));
    star(pos,(40+52*strength)*(.37+.63*pulse),white*(1-sa*sa),theta+.12);
    line(pos-across,pos+across,4,white*(.8*pulse));
    arc(pos,11+64*sa,accent*(1-sa),2,0,tau,.28,theta);
   }
   if(f<.51){
    float save=alpha;alpha*=1-ease((f-.28)*4.34);
    if(broken)dissonance(pt,.76+strength*.69,dir*.3*sin(f*8),0xff5364,seed%3==0,ease(f*3),seed);
    else note(pt,.62+strength*.71,dir*.22*sin(f*8),white,seed%3==0);
    alpha=save;
   }
   for(int j=0;j<10;j++){
    P q=pt+P{rnd(j+seed)*48-24,rnd(j*3+seed)*88};dot(q,2.1,accent*((1-e)*.92));
   }
   alpha=savedAlpha;
  }
 }
 alpha=prev;
}
