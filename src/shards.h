// Angular chips sample the same moving plate as the shot. Each turns about
// its own local axis, with perspective foreshortening and a grazing reflection.
void glass(float onset,P eye,bool last){
 float age=t-onset;
 if(age<0||age>.7)return;
 float zoom=1.12-.12*ramp(162.46,164.29);
 P off{1920*(1-zoom)*.23f,-(63+222*ramp(162.46,164.29))*1920*zoom/540};
 float keep=alpha;
 float scale=last?1.12+.78*sat((onset-161.86)/.79):.65+.64*sat((onset-155.245)/3.24);
 for(int i=0;i<int(120*scale);i++){
  int n=i+int(onset*100);
  float life=.32+.36*rnd(n+71),u=(age-.074*rnd(n))/life;
  if(u<=0||u>=1)continue;
  float a=6.283*rnd(n+17),z=rnd(n+283),rot=u*(3+7*z);
  P home=eye+pol(42+rnd(n+80)*(216+226*scale),a);
  if(home.y<0||home.x<0||home.x>1920||home.y>1080)continue;
  P mid=home+pol((147+927*z)*u*(.7+.34*scale),a+.18)+P{0,365*u*u};
  float size=(6+72*scale*pow(rnd(n+9),4))*(1+.93*u*z);
  P e=pol(size,a+rot*.37),b=e.rot(1.57)*((.14+.47*rnd(n+121))*cos(rot));
  P x=mid-e,y=mid+b,h=mid+e*.74-b*.53;
  alpha=keep*(1-.90*ease((mid.y-(last?790:640))/129))*ease(u*11)*(1-ease((u-.53)*2.13));
  if(last){
   auto uv=[&](P m){return P{(m.x-off.x)/(1920*zoom),(m.y-off.y)/(2560*zoom)};};
   P q=pol(size,a),l=q.rot(1.57)*.4;
   Col tone=white*(.87*alpha);
   v.push_back({x,uv(home-q),tone,4});v.push_back({y,uv(home+l),tone,4});v.push_back({h,uv(home+q),tone,4});
  }
  float catchLight=pow(abs(sin(rot+.61)),9);
  quad(x,y,h,x,(i%4?Col(0xc3daff):scarlet)*(.12+.63*catchLight));
  line(x,y,1.2,white*(.27+.73*catchLight));line(y,h,1,scarlet*.46);
 }
 alpha=keep;
}
