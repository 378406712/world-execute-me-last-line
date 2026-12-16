// Small mirror planes tumble towards the viewer, retaining the source texture.
void planes(P center,float age,int count,float zoom,bool eye){
 for(int i=0;i<count;i++){
  int id=91*i+329+(eye?int(round((t-age)*60))*13:0);
  float q=(age-rnd(id+1)*.085f)/(.39f+.39f*rnd(id+5));
  if(q<=0||q>=1)continue;
  float a=i*2.39996f+age*0.06f,dist=eye?96+260*rnd(id+2):65+125*rnd(id+2);
  P dir=pol(1,a),anchor=center+dir*dist;
  float depth=1/(1-.62*q),size=(30+127*pow(rnd(id+3),2))*depth;
  P pos=anchor+dir*(q*depth*(134+243*rnd(id+4)))+P{0,97*q*q};
  float spin=a+q*(rnd(id+6)-.5)*4;
  if(eye&&t>157.1&&i%7==1)size*=1+0.47*ease((t-157.1)/1.35);
  P x=pol(size,spin),y=x.rot(1.571)*(.68*cos(q*5+rnd(id+7)));
  P p=pos-x*.65,l=pos+x*.85+y*.14,r=pos+x*.22-y;
  float fade=ease(q*9)*(1-ease((q-.52)*2.09))*(1-ease((pos.y-579)/224));
  if(eye)fade*=.76*(1-ease((t-158.65)/.10));
  if(fade<.005)continue;
  auto uv=[&](P d){return P{(eye?.55f:.318f)+(anchor.x-center.x+d.x)/(1920*zoom),(eye?.284f:.297f)+(anchor.y-center.y+d.y)/((eye?1080:2560)*zoom)};};
  Col c=white*(fade*.96);
  quad(p,l,r,p,ink*(fade*.9));
  if(eye&&i%3==0)anchor={1062,294};
  v.insert(v.end(),{V{p,uv({-115,0}),c,4},V{l,uv({128,0}),c,4},V{r,uv({18,103}),c,4}});
  quad(p,l,r,p,(i%3?ice:red)*(fade*(.10+.18*pow(cos(9*q+i),8))));
  P bevel=P{3,4}*(depth*.85);quad(p,l,l+bevel,p+bevel,Col(0xbcedff)*(fade*.44));
  line(p,l,2.8,white*(fade*.85));line(l,r,1.6,ice*(fade*.74));line(r,p,2,red*(fade*.7));
  if(i%4==0)star(l,19*fade,white*fade);
 }
}
