// Folded-paper geometry. Wing panels rotate about the crease parallel to
// the keel. Project far wing, body and near wing in depth order.
P bezier(P a,P b,P c,P d,float s){
 float v=1-s;
 return a*(v*v*v)+b*(3*v*v*s)+c*(3*v*s*s)+d*(s*s*s);
}
void paper(P at,float size,float bank,float clock,float open,Col hue,bool reverse=false){
 float bend=.24+sin(clock)*.95,roll=.39+.14*cos(clock*.47);
 auto xyz=[&](float x,float y,float z){
  float h=cos(roll)*y-sin(roll)*z,depth=y*sin(roll)+z*cos(roll);
  return at+P{(reverse?-1:1)*(x+.23*z),h}.rot(bank)*(size*4.5/(4.5+depth));
 };
 auto tri=[&](P a,P b,P c,Col col){
  quad(a,b,c,a,col);line(a,b,1.25,white*.85);line(b,c,1.2,white*.7);line(c,a,1,white*.7);
 };
 P m=xyz(-.22,.06,0),nose=xyz(.35,.01,0),chest=xyz(-.07,.29,0);
 P tip=xyz(1.06,-.4,0),head=xyz(.79,-.56,0),throat=xyz(.77,-.4,0);
 P tail=xyz(-1.22,-.48,0),spine=xyz(-.12,-.13,0);
 glow(at,size*2.1,hue*.48);
 auto wing=[&](float side){
  float z=side*cos(bend)*open,y=-sin(bend)*open;
  P a=xyz(-.49-.27*open,y*1.06-.1,z*1.27);
  P b=xyz(-.49,y*.46,z*.37),c=xyz(-.32,y*.49-.08,z*.55);
  tri(a,b,m,side>0?Col(0x716ac9):hue*.83);
  tri(a,m,c,hue);tri(c,m,nose,0xc9bdff);
  tri(a,c,nose,side>0?Col(0xfffae9):Col(0xffd5b5));
 };
 wing(1);
 tri(tail,m,chest,hue);tri(tail,spine,m,white);
 tri(m,nose,chest,0x8c73b7);tri(m,spine,nose,hue);
 tri(chest,head,nose,white);tri(nose,head,throat,hue);tri(head,tip,throat,white);
 wing(-1);
}
template<class Path>void comet(Path pos,float u,float length,Col color,float width){
 P prev=pos(u);
 for(int k=1;k<=58;k++){
  float x=k/58.f;
  P q=pos(max(0.f,u-length*x));
  line(q,prev,width*(1-x)+.7,color*(1-x));
  if(k%3==0)dot(q+pol(21*x,k*6.73+t*3),2.8*(1-x),white*(1-x));
  prev=q;
 }
}
void fountain(P center,float phase,float size,Col col,int count){
 for(int j=0;j<count;j++){
  float a=j*2.39996,u=sat(phase*1.25-.25*rnd(j+183)),dist=size*(.21+.79*rnd(j));
  P p=center+pol(dist*(1-pow(1-u,2)),a)+P{0,u*u*size*.15};
  P dx=pol((3+19*rnd(j+251))*sin(u*3.14),a+u*3),dy=dx.rot(1.57)*.28;
  quad(p-dx,p+dy,p+dx,p-dy,(j%4?col:white)*(1-u));
 }
}
void sendCrane(float f){
 float z=1.19-.18*ease(f);
 art(13,z,.38,.25,.98);
 auto screen=[&](P q){return q*(2.5*z)+P{1920*.38,270}*(1-z);};
 P palm=screen({525,201}),bird=screen({693,136}),chest=screen({210,218});
 auto path=[&](float u){
  if(u<.37)return bezier(chest,chest+P{127,-345},palm+P{-176,175},palm,u/.37);
  return bezier(palm,palm+P{-115,-398},bird+P{-242,-218},bird,(u-.37)/.63);
 };
 float v=.37*ease(f/.32)+.63*ease((f-.32)/.65);
 float spread=ease(f*2.8);
 dust(.54,white,1.3);
 glow(palm,303,gold*(.28+.48*hit));glow(chest,177,blue*(1-f));
 for(int j=0;j<3;j++){
  float u=frac(2*f+j/3.f);
  arc(palm,24+207*u,gold*((1-u)*spread),2,0,tau,.26,-.16);
 }
 // The first pulse crosses her sleeve and draws the constellation overhead.
 for(int j=0;j<32;j++){
  float u=j/32.f,w=ease((f-.22)*3.8-u*2);
  P m=screen({322+430*u,114+34*sin(7*u)-49*rnd(j+121)});
  if(j>0){
   float l=(j-1)/32.f;
   P pre=screen({322+430*l,114+34*sin(7*l)-49*rnd(j+120)});
   line(pre,m,1.3,gold*(.58*w));
  }
  star(m,w*(6+12*spec[j]),white*w);
 }
 comet(path,v,.38,gold,4);
 P p=path(v);
 star(p,35+24*hit,white);
 if(f>.25){
  alpha=ease((f-.25)*8)*(1-ease((f-.86)*8));
  paper(p,47+51*sin((v-.37)*5),-.23+.46*sin(f*7),t*11,ease((f-.25)*8),0xffda8f);
  alpha=1;
 }
 fountain(palm,(f-.26)*1.83,348,0xffdcab,88);
 if(f>.83){glow(bird,225,gold*ease((f-.83)*6));fountain(bird,(f-.83)*4,317,gold,68);}
 caption();
}
// An expanding hypercube is projected into 3D, then compressed onto
// the plane of the raised fingers. A travelling wave carries the collapse
// to the two edges of the frame.
void challenge(float f){
 float z=1+.043*ease(f);
 art(21,z,.23,.22);
 auto screen=[&](P p){return p*z+P{442,238}*(1-z);};
 P finger=screen({1032,430}),mark=screen({494,434});
 float fold=ease((f-.58)*4.5),force=ease(f*3.1);
 P center=bezier(screen({1745,216}),screen({1750,550}),screen({1434,599}),finger,ease(f*1.47));
 center.y-=43*sin(f*4.29)*(1-fold);
 auto vertex=[&](int i){
  float x=i&1?1:-1,y=i&2?1:-1,z=i&4?1:-1,w=i&8?1:-1;
  P a=P{x,w}.rot(.47+f*4.1),b=P{y,z}.rot(.69+f*2.8);
  float r=(134-84*ease(f*1.54)+11*hit)*force/(1.63-a.y*.39);
  P u=P{a.x,b.x}.rot(f*2.15)*(r*3.5/(3.5+b.y));
  return center+P{u.x*(1+fold*1.9),u.y*(1-fold)}.rot(-.13);
 };
 glow(center,385,blue*.68);
 alpha=force*(1-ease((f-.808)*14));
 for(int i=0;i<16;i++){
  P q=vertex(i);
  if((i&3)==0)quad(q,vertex(i|1),vertex(i|3),vertex(i|2),Col(0x6044c8)*.27);
  for(int d:{1,2,4,8})if(!(i&d)){
   P b=vertex(i|d);
   line(q,b,5.8,blue*.36);line(q,b,1.8,d==8?ice:white);
   dot(q+(b-q)*frac(t*1.41+i*.114+d*.3),3,white);
  }
  star(q,10+12*hit,white);
 }
 alpha=1;
 for(int j=0;j<4;j++){
  float d=frac(f*2.61+j*.25);
  arc(finger,28+d*221,Col(0xe3d6ff)*((1-d)*.89*force),2.2,0,tau,.35,-.12);
 }
 if(f>.52){
  float g=ease((f-.52)*3.85);
  auto cut=[&](float u){return bezier(finger,finger+P{-194,205},mark+P{134,-18},mark,u);};
  comet(cut,g,.66,0xffd9fb,6);star(cut(g),48,white);
 }
 if(f>.728){
  float u=sat((f-.728)*3.67);
  arc(finger,u*1370,white*(1-u),6,0,tau,.48,-.12);
  glow(finger,490,white*sin(u*3.14)*.69);
  fountain(finger,u,1048,0xbca2ff,237);
  for(int j=0;j<26;j++){
   float v=rnd(j+7);
   P p=finger+pol(1250*u*(.38+.72*v),j*2.4);
   P l=pol((32+89*v)*sin(u*3.14),j+3*u),m=l.rot(1.18)*.39;
   quad(p-l,p+m,p+l,p-l,(j%4?blue:red)*.52);
   line(p+m,p+l,2,white*.83);line(p-l,p+m,1,white*.59);
  }
 }
 star(mark,23+28*hit,white);star(finger,27+58*fold,white);
 glitch=.49*ease((f-.91)*11);
 caption();
}
