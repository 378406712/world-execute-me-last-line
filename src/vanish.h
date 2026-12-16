// Fixed UVs keep the reflected portrait on each independently tumbling facet.
void fallingGlass(int n,P a,P b,P c){
 auto world=[&](P uv){return a+(b-a)*uv.x+(c-a)*uv.y;};
 auto facet=[&](P x,P y,P z,int id,bool chip){
  P uv=(x+y+z)*(1.f/3),origin=world(uv);
  float seed=rnd(id+143),span=rnd(id+31);
  float start=10059+4*(uv.x+uv.y)+5*seed;
  if(chip){
   origin=P{626,584}+pol(52+293*seed,rnd(id+14)*tau);
   start=10059+5*span;
   if(n<start)return;
  }
  float time=max(0.f,(n-start)/60.f);
  float vx=(origin.x-1070)*.57+(rnd(id+11)-.5)*(chip?1340:860);
  float vy=(origin.y-400)*.34+60+span*392;
  float tumble=time*(4+8*seed),yaw=time*(rnd(id+17)-.5)*14;
  float spin=(rnd(id+6)-.5)*time*8;
  float depth=1+time*(rnd(id+9)-.5)*.56;
  P center=origin+P{vx*time,vy*time+2620*time*time};
  if(center.y>1330)return;
  auto project=[&](P coord,float thickness=0.f){
   P s=world(coord)-world(uv);
   float h=s.y*cos(tumble)-thickness*sin(tumble);
   float w=s.y*sin(tumble)+thickness*cos(tumble);
   float d=w*cos(yaw)-s.x*sin(yaw);
   return center+P{s.x*cos(yaw)+w*sin(yaw),h}.rot(spin)*(depth*1450/(1450-d));
  };
  P l=project(x),m=project(y),r=project(z);
  float opening=ease((n-start+4)/7);
  float flash=pow(abs(sin(tumble*1.39+yaw*.64)),14);
  float edge=opening*(.38+.61*flash);
  float facing=abs(cos(tumble)*cos(yaw));
  float vis=(chip?.56f:1.f)*(1-.22*opening);
  auto rim=[&](P p,P q,P from,P to){
   P pp=project(from,3.4),qq=project(to,3.4);
   quad(p,q,qq,pp,Col(0x6686ae)*(opening*.8));
   line(pp,qq,1.25,ice*(edge*.76));
  };
  rim(l,m,x,y);rim(m,r,y,z);rim(r,l,z,x);
  Col shade=white*vis;
  v.insert(v.end(),{V{l,x,shade,40},V{m,y,shade,40},V{r,z,shade,40}});
  quad(l,m,r,l,Col(0xc9efff)*(opening*(.42*flash+.21*(1-facing))));
  line(l,m,1.7,white*edge);line(m,r,1.3,ice*(edge*.75));line(r,l,1.2,white*(edge*.52));
 };
 auto split=[&](auto&& self,P x,P y,P z,int id,int depth)->void{
  if(!depth){facet(x,y,z,id,false);return;}
  auto d=[&](P p,P q){P delta=world(p)-world(q);return hypot(delta.x,delta.y);};
  if(d(y,z)>d(x,y)&&d(y,z)>=d(z,x))swap(x,z);
  else if(d(z,x)>d(x,y))swap(z,y);
  P cut=mixP(x,y,.29+.42*rnd(id+53));
  self(self,x,cut,z,id*2,depth-1);self(self,cut,y,z,id*2+1,depth-1);
 };
 split(split,{0,0},{1,0},{0,1},1,5);
 for(int i=0;i<32;i++){
  P p{.05f+.41f*rnd(i+68),.04f+.31f*rnd(i+24)};
  float length=.018+.097*rnd(i+1);
  facet(p,p+P{length,.02},p+P{.013,length*.46},301+i,true);
 }
 float hold=1-ease((n-10059)/6.f);
 line(a,b,4,white*hold);line(b,c,3,ice*hold);line(c,a,2,white*hold);star(a,36,red*hold);
}
