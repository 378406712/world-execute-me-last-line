// A crystal astrolabe boots up and contracts into the nascent planet.
void genesis(){
 float a=phase(7,8),b=phase(8,9),turn=ease((t-10.55)/.88);
 float ready=ease(a*1.25),flight=1-turn;
 P o{960+394*turn,378+96*turn};
 float r=158+118*turn+14*hit;
 sky(Col(0x5651ce),o);
 Col mint=0x97f9ff, lilac=0xe0b6ff;
 for(int side:{-1,1}){
  for(int j=0;j<6;j++){
   float y=o.y+(j-2.5)*96,off=465+abs(j-2.5f)*76;
   P end=o+P{side*off,y-o.y},q=end+P{side*127,0};
   P l=q+P{side*112,(j-2.5)*39},m=l+P{side*760,0};
   float z=flight*(.34+.48*spec[j+10]);
   Col c=(j%2?lilac:mint)*z;
   line(end,q,1.3,c);line(q,l,1.3,c);line(l,m,1.3,c);
   float f=frac(t*1.34+j*.44);
   star(q+(l-q)*f,11,c);dot(end,5,c);
   for(int i=0;i<9;i++)rect(l.x+i*13*side,l.y-10,7,6,c*(i<ready*9?1:.24));
  }
 }
 // Back and front arcs are projected separately to enclose the globe.
 auto orbit=[&](bool front){
  for(int j=0;j<3;j++){
   auto pos=[&](float u){
    float ang=j*1.0472+.42*(t-10);
    return o+P{(r+139)*cos(u),(r+139)*(.24+.13*cos(t*1.6+j))*sin(u)}.rot(ang);
   };
   float start=(front?0:M_PI);
   for(int k=0;k<100;k++){
    float u=start+.031416*k;
    line(pos(u),pos(u+.031416),1.6,(j==2?gold:mint)*(front?.58:.44));
   }
   float u=frac((t*1.8+j*2.09)/tau)*tau;
   if((u<M_PI)==front){glow(pos(u),74,blue);star(pos(u),18+hit*16,white);}
  }
 };
 orbit(false);
 glow(o,r*2.7,blue*.88);dot(o,r,0x0d1030);glow(o+P{-r*.29f,-r*.39f},r*1.4,Col(0x534daf)*.84);
 // Staggered longitudes and alternating triangular cells carry a travelling wave.
 auto mapSphere=[&](int i,int j,float& depth){
  float lat=(j/18.f-.5)*M_PI,theta=(i+(j%2)*.5)*tau/32+(t-9.92)*1.56;
  float z=sin(theta)*cos(lat);depth=z;
  float rad=r*(1+.06*spec[(i+j)%43]*sin(3*theta+2*lat));
  return o+P{cos(theta)*cos(lat),sin(lat)}.rot(-.36)*rad;
 };
 for(int i=0;i<32;i++)for(int j=0;j<18;j++){
  float z,h;P p=mapSphere(i,j,z);
  if(z<-.1)continue;
  float wave=exp(-pow((j-20*frac(.67*(t-9.92)))*.53,2));
  Col c=(i%6?mint:lilac)*((.18+.35*z+.36*wave)*(.4+.6*turn));
  line(p,mapSphere(i+1,j,h),1.1,c);line(p,mapSphere(i,j+1,h),1.3,c);
  if((i+j)%3==0)line(p,mapSphere(i+1,j+1,h),1,c*.47);
  if(rnd(i*33+j)>.63)dot(p,1.8+3*wave,white*(.54+.36*wave));
 }
 arc(o,r,ice*.78,2);
 for(int j=0;j<530;j++){
  float u=rnd(j+81),theta=j*23.36+t*.64;
  float f=ease(a*1.55-u*.58);
  P p=o+pol(r+25+970*(1-f)+u*36,theta);
  float s=2+5*rnd(j+811);
  rect(p.x,p.y,s,s,(j%5?mint:pink)*(flight*(.28+u*.65)));
  line(p,p+pol((1-f)*45,theta),1,mint*((1-f)*.48));
 }
 orbit(true);
 float outer=r+167;
 arc(o,outer,lilac*.52,1.3);
 for(int j=0;j<144;j++){
  float h=j*tau/144-1.57;
  line(o+pol(outer+6,h),o+pol(outer+11+spec[j%48]*23,h),j%6?1.3:3,(j<ready*144?(j%6?mint:white):blue)*.87);
 }
 arc(o,outer-8,gold,4,-1.57,tau*ready);star(o+pol(outer-8,tau*ready-1.57),24,white);
 if(turn<1){
  alpha=flight;
  dot(o,119,ink*.9);glow(o,210,blue*.53);
  knot(o,88*pop(a*4),white,-.63*(1-ready));
  txt(num(round(ready*100),3)+"%",{o.x,792},0,38,mint,.5,4);
  txt("INITIALIZATION",{960,927},5,128,white,.5,5);
  txt("初始化",{960,1010},4,48,white,.5,8);
  alpha=1;
 }
 if(idx==8){alpha=ease(b*5);lyric("Set up our new","WORLD",{138,444},since(8),white,0,171);alpha=1;}
}
