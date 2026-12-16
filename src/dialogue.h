// The train window is also a conversation. Each repeat of "you have left"
// releases one more message, then the delivery marks lose their connection.
void typing(P p,Col c){
 for(int j=0;j<3;j++){
  float b=.5+.5*sin(7*t-1.05*j);
  dot(p+P{28*j,-8*b},4+3*b,c*(.4+.6*b));
 }
}
void bubble(P p,S str,float appear,bool mine,float fade=1){
 float w=width(str,4,44,2)+92;
 float a=pop(appear*1.45);
 P q=p+P{mine?-22*(1-a):22*(1-a)-w,-54+19*(1-a)};
 float save=alpha;
 alpha*=a*fade;
 Col c=mine?Col(0xcab4ff):Col(0x99e5ff);
 rect(q.x+3,q.y+9,w,94,ink*.43,14);
 rect(q.x,q.y,w,94,c*.96,mine?14:15);
 txt(str,q+P{46,62},4,44,mine?white:Col(0x19162b),0,2,sat((appear-.04)*1.04));
 alpha=save;
}
void receipt(P p,int state,float age){
 alpha*=ease((age-.18)*6);
 float bloom=sat((age-.24)*3.3);
 if(bloom>0&&bloom<1)arc(p,14+30*bloom,(state==0?ice:state==1?gold:red)*(.82*(1-bloom)),2.5);
 if(!state){
  for(int j=0;j<2;j++){
   P o=p+P{j*9,0};
   line(o-P{9,8},o,3.5,ice);line(o,o+P{16,-18},3.5,ice);
  }
 }else if(state==1){
  arc(p,11,gold,2.6,t*4,4.8);dot(p+pol(11,t*4),3,gold);
 }else{
  arc(p,14,Col(0xff728c),3);line(p-P{0,8},p+P{0,2},2.6,red);dot(p+P{0,7},2,red);
 }
 alpha=1;
}
void train(float f){
 art(18,1.028+.09*ease(f),.71,.31,1-.28*ease(f));
 rect(0,0,1140,1080,ink*.78,10);
 for(int i=0;i<155;i++){
  float speed=.049+.21*pow(rnd(i+370),3);
  float y=820*frac(rnd(i+200)+speed*t),x=1020*rnd(i+342)-y*.045;
  float a=.36*sat((810-y)/230)*ease(y*.01)*rnd(i+352);
  line({x+1,y-speed*164},{x,y},1.25,ice*a);dot({x,y},2,white*a);
 }
 for(int j=0;j<10;j++){
  float u=frac(t*.45+j*.172),y=504+102*cos(j*31);
  P o{1040*u,y};float a=.38*sin(3.14159*u);
  glow(o,75,gold*a);line(o,o-P{70,0},4,gold*(a*.63));
 }
}
void chat(){
 float f=phase(64,70);
 P p{960,440};
 if(idx<=76){
  float s=phase(70,77);
  train(phase(64,77));
  int m=idx<72?0:idx<74?1:2;
  mono=.75*ease(s*1.37);
  Col c=m==0?ice:m==1?gold:red;
  float scroll=ease((t-110.48)*1.5);
  P head{148,126};
  arc(head,40,c*.37,1.4);star(head,28,c);arc(head,41,c,2,t,1.1);
  txt("You",head+P{66,17},8,62,white,0);
  line({339,130},{634,130},1,white*.44);
  S state[]={"ONLINE","AWAY","OFFLINE"};
  txt(state[m],{852,138},0,28,m==2?Col(0xff8797):c,1,3);
  dot({880,129},7,c);glow({880,129},43,c*(.4+.5*hit));
  if(scroll<1){
   alpha=1-scroll;
   P o{477,361-122*scroll};
   for(int j=0;j<76;j++){
    float x=o.x+(j-38)*8.4;
    float h=3+spec[abs(j-38)]*pow(sin(j*3.1416/76),.62)*75;
    line({x,o.y-h},{x,o.y+h},3.2,j<76*f?ice:white*.49);
   }
   for(int d:{-1,1})arc(o+P{d*294,0},98+hit*10,ice*.6,2,d>0?-1.14:2,2.28);
   if(idx<67)typing({691,574},ice);
   alpha=1;
  }
  if(idx>=67)bubble({892,574-314*scroll},"等我一下，马上回来。",since(67)*1.37,false,1-.48*s);
  if(idx>=70){
   S msg[]={"好，我等你。","还在吗？","听得见吗？","……"};
   S stamp[]={"00:01","00:05","03:00","09 DAYS"};
   float tail=344+min(3.f,max(0.f,float(idx-71)+pop(since(idx)*2.3)-1))*119;
   line({151,352},{151,tail},1.4,white*.46);
   if(idx==70)typing({258,396},white);
   for(int j=0;j<4;j++)if(idx>=71+j){
    float age=since(71+j),y=392+j*119,fade=1-.33*ease((age-.8)*.45);
    float h=pop(age*3);
    Col cc=j==0?ice:j==1?gold:red;
    if(j==0){
     dot({151,y},36,ink);arc({151,y},34,ice*.67,1.4);knot({151,y},23,white);
    }else{
     dot({151,y},13,ink);star({151,y},14*h,cc);glow({151,y},61,cc*(1-ease(age*2)));
    }
    if(age<.14)typing({271,y},white);
    bubble({224,y},msg[j],(age-.1)*2.05,true,fade);
    txt(stamp[j],{842,y+5},0,26,white*(.58+.40*fade),1,1,h);
    receipt({875,y+(j==0?6:0)},min(j,2),age);
   }
   if(idx>=73&&idx<75){
    float u=ease(since(73)*2.4);P g{1260-319*u,542};glow(g,122,gold*.53);line(g-P{45,0},g+P{45,0},2,gold);star(g,23,gold);
   }
   if(idx>=75){
    float q=ease(since(75)*.92);
    for(int i=0;i<320;i++){
     float b=ease(q*2-rnd(i+10)),y=215+rnd(i)*580;
     P pt{165+735*rnd(i+644)+b*b*690,y-b*242};
     rect(pt.x,pt.y,2+4*b,2+3*b,(i%4?white:red)*(b*(1-b)*2));
    }
    rect(0,0,1920,1080,ink*(.9*q),10);
   }
   if(idx==76)fill(ink*ease(since(76)*1.8));
  }
 }else if(idx<83){
  float z=sat((t-caps[77].a)/(121.49-caps[77].a))*.77f;sky(blue);mono=.81-z*.5;
  for(int i=0;i<680;i++){
   float x=rnd(i+4)*1020-510,y=rnd(510+i)*426-213;
   float a=ease(z*2.3-rnd(i+12)*1.23),h=rnd(i+1)*9;
   P pt=p+P{x,y}+pol(a*958,h+t*.19);
   rect(pt.x,pt.y,3+11*a,3+11*a,(i%6?white:ice)*(.66-.53*a));
  }
  box(450,227,1020,426,white*(1-z));rect(507,275,904,331,ink*(1-z));
  txt("memory.clear()",{960,425},0,63,white*(1-z));
  txt(num(max(0,int(4096*(1-ease(z*1.34)))),4)+" bytes",{960,519},0,25,ice,.5,3);
  line({690,562},{690+540*(1-ease(z*1.34)),562},3,pink);
  if(idx==82){art(20,1.5-.35*phase(82,83),.75,.38,.87);dust(.5);}
 }
 caption();
}
