// Subdivide the original plane, retaining its reflection in local UV space.
// The edge-on instant becomes the diagonal seam between the two keyboards.
void dissolvePane(int n,P a,P b,P c){
 P top{1089,-30},bottom{844,896};
 auto seam=[&](float s){return mixP(top,bottom,s);};
 auto world=[&](P uv){return a+(b-a)*uv.x+(c-a)*uv.y;};
 auto pieces=[&](auto&& self,P x,P y,P z,int id,int depth)->void{
  if(depth){
   auto d=[](P p,P q){return hypot(p.x-q.x,p.y-q.y);};
   if(d(y,z)>d(x,y)&&d(y,z)>=d(z,x))swap(x,z);
   else if(d(z,x)>d(x,y))swap(z,y);
   P cut=mixP(x,y,.34+.32*rnd(id+53));
   self(self,x,cut,z,id*2,depth-1);self(self,cut,y,z,id*2+1,depth-1);
   return;
  }
  P uv=(x+y+z)*(1.f/3),origin=world(uv);
  float seed=rnd(id+143),start=10073+4*uv.x+2*seed;
  float u=sat((n-start)/(16+7*rnd(id+63)));
  float open=ease((n-10070)/6.f),fold=ease(u);
  float spread=sin(3.14159*u);
  float s=.16+.58*uv.y+.09*seed;
  P end=seam(s),push=pol(55+148*seed,6.28*rnd(id+9));
  P pos=mixP(origin,end,fold)+push*spread;
  float turn=(seed-.5)*4*u;
  auto move=[&](P p){
   P r=world(p)-origin;
   r.x*=cos((2.3+3*seed)*u);
   return pos+r.rot(turn)*(1-ease(u*.99));
  };
  P l=move(x),m=move(y),r=move(z);
  float vis=1-ease((u-.58)/.42);
  Col tint=white*vis;
  if(vis>.001){
   v.insert(v.end(),{V{l,x,tint,40},V{m,y,tint,40},V{r,z,tint,40}});
   float light=open*vis*(.28+.61*pow(abs(cos(6*u+id)),8));
   quad(l,m,r,l,ice*(light*spread*.24));
   line(l,m,1.6,white*light);line(m,r,1.1,ice*light);line(r,l,1.3,white*(light*.57));
  }
  if(u>0&&u<1){
   float flash=spread*(.37+.63*seed);
   P p=mixP(pos,end,ease((u-.62)/.38));
   glow(p,61,ice*(flash*.54));star(p,8+13*flash,white*flash);
   line(p,p+(pos-end)*(.17*fold),1.4,ice*(flash*.6));
  }
 };
 pieces(pieces,{0,0},{1,0},{0,1},1,5);
 float edge=1-ease((n-10073)/6.f);
 line(a,b,4,white*edge);line(b,c,3,ice*edge);line(c,a,2,white*edge);
 float lock=ease((n-10081)/10.f);
 P hub=seam(.63);
 float enter=ease((n-10073)/20.f);
 auto ingress=[&](float u){return bezier(a,a+P{33,27},hub+P{-65,102},hub,u);};
 if(n<=10093){
  comet(ingress,enter,.27,scarlet,3);
  star(ingress(enter),36,red);
 }
 if(n<10086){
  float f=ease((n-10077)/10.f);
  line(seam(.5-.46*f),seam(.5+.46*f),2.4,ice*f);
 }
 if(n>=10093){
  float q=ease((n-10093)/20.f);
  auto route=[&](float u){return bezier(hub,{1080,403},{1279,709},{1438,613},u);};
  float fade=1-ease((n-10113)/7.f);
  comet(route,q,.31,scarlet*fade,3.4);
  P p=route(q);glow(p,116,red*(.67*fade));star(p,33*fade,white*fade);
 }
 glow(hub,135,ice*(lock*(1-ease((n-10093)/8.f))*.61));
}
