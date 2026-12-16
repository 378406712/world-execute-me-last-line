#include <metal_stdlib>
using namespace metal;
struct Vertex { float x,y,u,v,r,g,b,a,k; };
struct Frag {float4 p [[position]];float2 uv;float4 c;float k;};
vertex Frag vert(uint i [[vertex_id]],const device Vertex* v [[buffer(0)]]){
 Vertex a=v[i];return {float4(a.x/960-1,1-a.y/540,0,1),float2(a.u,a.v),float4(a.r,a.g,a.b,a.a),a.k};
}
constexpr sampler sm(coord::normalized, address::clamp_to_edge,filter::linear);
fragment float4 paint(Frag f [[stage_in]],texture2d<float> atlas [[texture(0)]],texture2d<float> art [[texture(1)]],texture2d<float> badge [[texture(2)]],texture2d<float> vision [[texture(3)]],texture2d<float> original [[texture(4)]],texture2d<float> closeup [[texture(5)]],texture2d<float> alt [[texture(6)]],constant float4 &fx [[buffer(0)]]){
 float2 q=f.uv;float4 c=f.c;float d=length(q);
 switch(int(f.k+.5)){
 // Lighting pass in the local coordinates of each painting, before subtitles.
 case 24:case 25:case 26:case 27:case 28:case 29:case 30:case 31:case 32:{
  int kind=int(f.k+.5);
  float time=fx.x;
  float2 p=q*((kind==28||kind==31)?float2(720,405):float2(540,720));
  float3 rgb;
  if(kind==32){rgb=alt.sample(sm,q).rgb;kind=25;}else if(kind==31){
   rgb=alt.sample(sm,q).rgb;
   float f=smoothstep(125.36,125.80,time);
   float shape=length((q-float2(.41,.35))*float2(1.77,1.));
   c.a*=smoothstep(0.,.48,1.95*f-shape);
  }else rgb=art.sample(sm,q).rgb;
  float lit=smoothstep(.17,.84,rgb.b);
  if(kind==24||kind==29){
   float a=(kind==24?time-12.736:time-194.786);
   float2 h=(p-float2(92,314));
   float wave=length(h)-a*181.;
   float shine=exp(-.00045*wave*wave);
   float pulse=exp(-length(h)*.012)*(.7+.29*sin(6.*a));
   float3 hue=kind==24?float3(.57,.4,1.):float3(1.,.69,.34);
   rgb*=.88+.11*cos(.021*p.x+.017*p.y-2.*a);
   rgb+=hue*(.20*pulse+(.03+.33*lit)*shine);
  }else if(kind==25){
   float v=smoothstep(15.83,18.56,time);
   float b=((622.-p.y)/407.)-v;
   float center=350.+112.*exp(-pow(abs(p.y-292.)/49.,2.))-53.*smoothstep(325.,580.,p.y);
   float light=exp(-.000108*(p.x-center)*(p.x-center));
   rgb*=.62+.38*smoothstep(-.22,.02,-b);
   rgb+=float3(1.,.56,.18)*light*exp(-190.*b*b)*(.22+lit*.82);
   if(time<16.20){
    float u=smoothstep(15.83,16.2,time);
    c.a*=smoothstep(0.,.38,1.65*u-q.x-.18*q.y);
   }
  }else if(kind==26||kind==27){
   bool dusk=kind==27;
   float v=dusk?smoothstep(121.56,124.26,time):smoothstep(84.91,87.1,time);
   float yy=dusk?280.:306.;
   float w=max(0.,p.y-yy);
   float stairs=(1.-smoothstep(0.,9.,abs(p.x-388.)-29.-w*.42))*smoothstep(yy-2.,yy+1.,p.y);
   float u=(p.y-yy)/289.;
   float pos=floor(30.*sqrt(max(0.,u)))/30.;
   float dist=dusk?(v-pos):(v-1.+pos);
   float a=smoothstep(-.068,.035,dist);
   rgb*=1.-stairs*.62*(dusk?a:1.-a);
   rgb+=stairs*exp(-325.*dist*dist)*(dusk?float3(.61,.02,.08):float3(.63,.38,.95))*(.34+lit);
   if(dusk){
    float2 m=p-float2(163,34);
    float eclipse=1.-smoothstep(64.,68.,length(m-float2(144.*smoothstep(122.4,125.2,time),-3.)));
    float disc=1.-smoothstep(61.,67.,length(m));
    rgb=mix(rgb,float3(.047,.023,.091),disc*eclipse*.96);
    rgb+=float3(.72,.032,.056)*exp(-.000090*dot(m,m))*v*.44;
    rgb*=1.-.28*v;
   }
  }else if(kind==28||kind==31){
   float r=length(p-float2(390.,154.));
   float delta=r-610.*(time-127.05);
   float down=length((p-float2(369.,366.))*float2(.64,2.))-(time-128.20)*535.;
   rgb+=float3(.32,.48,.65)*(.16+lit)*exp(-.00048*delta*delta);
   rgb+=float3(.8,.04,.1)*(.21+lit)*exp(-.0013*down*down);
   if(time>128.1)rgb*=1.-.35*smoothstep(128.1,129.,time);
  }else{
   float rad=length(p-float2(101,443));
   float wave=fract(fx.z*.5-rad*.0026);
   float strength=exp(-18.*wave);
   rgb+=float3(.68,.015,.06)*strength*(.07+.55*lit);
   float eye=length((p-float2(172,213))*float2(.63,1.2));
   rgb+=float3(1.,.01,.03)*exp(-eye*.15)*(.5+.46*fx.y);
   if(time>169.)rgb=mix(rgb,float3(dot(rgb,float3(.26,.57,.17)))*float3(.94,.97,1.1),smoothstep(169.7,171.8,time)*.59);
  }
  c.rgb*=rgb;
  break;
 }
 case 38:case 39:{
  float a=badge.sample(sm,q).a;
  float2 d=float2(f.k>38.5?.014:.007,0.);
  float2 edge=float2(badge.sample(sm,q+d).a-badge.sample(sm,q-d).a,badge.sample(sm,q+d.yx).a-badge.sample(sm,q-d.yx).a);
  float light=dot(edge,float2(.47,.78));
  float shine=exp(-pow(abs(q.x+.53*q.y-fract(fx.x*.94+.08)*1.95+.14)*11.,2.));
  float3 ruby=mix(float3(.67,.012,.096),float3(1.,.105,.21),.75+.24*cos(16.*q.y-6.*q.x));
  float3 pearl=mix(float3(.61,.53,1.),float3(1.,.96,1.),.63+.37*cos(q.y*12.-q.x*5.));
  c.rgb=(f.k>38.5?ruby:pearl)*(1.+.42*min(light,0.))+.54*max(light,0.)+.34*shine;
  c.a*=a;
  break;
 }
 case 40:{
  float2 uv=float2(.18+.34*q.x+.09*q.y,.14+.25*q.y-.015*q.x);
  float3 refl=art.sample(sm,uv).rgb;
  float rim=min(min(q.x,q.y),1.-q.x-q.y);
  float glint=exp(-pow(abs(q.x-.52*q.y-(fx.x-162.34)*2.15)*13.,2.));
  float fres=exp(-max(0.,rim)*67.);
  float2 pr=float2(.0009+.004*fres,.001);
  refl.r=art.sample(sm,uv+pr).r;refl.b=art.sample(sm,uv-pr).b;
  c.rgb=refl*float3(.77,.94,1.15)+float3(.065,.105,.16)+float3(.37,.53,.63)*(glint+.68*fres);
  c.a*=.80+.18*fres;
  break;
 }
 case 36:{
  float2 pt=q*float2(1672.,941.);
  float3 col=alt.sample(sm,q).rgb;
  float m=smoothstep(.20,.43,max(col.r,col.g));
  float top=1.-smoothstep(421.,496.,pt.y);
  float edge=smoothstep(258.,365.,pt.x)*(1.-smoothstep(675.,738.,pt.x));
  c.a*=edge*mix(m,1.,top)*(1.-smoothstep(619.,652.,pt.y));
  float lum=dot(col,float3(.31,.46,.23));
  c.rgb=mix(float3(.045,.026,.122),float3(1.05,.80,.90),lum);
  c.rgb+=float3(.36,.02,.04)*smoothstep(.37,.84,col.b-col.r)*1.7;
  break;
 }
 case 37:{
  float2 uv=q*float2(8.,1.);
  float x=fract(uv.x+.41*uv.y);
  float key=step(.07,x)*(.45+.43*uv.y);
  if(uv.y<.66&&x<.47&&int(floor(uv.x))%7!=2&&int(floor(uv.x))%7!=6)key=.08;
  c.rgb=float3(.71,.85,1.)*key;
  break;
 }
 case 33:{
  float age=(fx.x-51.193)/3.72;
  float spin=.57*min(age,.952)+1.6*smoothstep(.49,.87,age);
  float2 p=(q-float2(.5,418./1080.))*float2(1.77778,1.);
  float r=length(p);
  float start=.57*.49;
  float theta=fract((-atan2(p.y,p.x)-.65)/6.283185-start);
  // The minute hand wipes a new epoch into the lake with a slight delay
  // at the rim. The second turn carries the last traces of the old one away.
  float sweep=spin-start-.22*max(0.,r-.31);
  float edge=sweep-theta;
  float reveal=smoothstep(-.018,.091,edge);
  if(age<.49)reveal=0.;
  float2 v=q-.5;
  float2 a=v/(1.+.03*age+.026*smoothstep(.43,.89,age))+.5;
  float2 b=v/(1.074-.064*smoothstep(.42,1.,age))+.5;
  float waves=sin(388.*q.y-10.*age+3.*sin(62.*q.x+4.*age));
  float2 off=float2(sin(274.*q.y+11.*age),waves)*.0024*smoothstep(.736,.89,q.y);
  float3 now=art.sample(sm,a+off).rgb;
  float3 then=alt.sample(sm,b-off).rgb;
  float3 bg=mix(now,then,reveal);
  float glint=pow(max(0.,waves),7.)*smoothstep(.78,.97,q.y);
  bg+=glint*bg*.74;
  float stroke=exp(-5100.*edge*edge)*smoothstep(.48,.54,age);
  bg+=float3(1.,.73,.38)*stroke*.78;
  float wave=fract((r-.32)*1.8-spin);
  bg+=mix(float3(.14,.64,1.),float3(1.,.51,.096),reveal)*exp(-wave*14.)*(.066+.61*bg);
  c.rgb=bg*(.90-.58*(1.-smoothstep(0.,.205,q.y)));
  break;
 }
 case 34:case 35:{
  float a=(fx.x-44.282)/3.22;
  float2 uv=q;
  float3 rgb=art.sample(sm,uv).rgb;
  float2 box=abs(uv*float2(1672.,941.)-float2(530.,519.));
  float repair=(1.-smoothstep(171.,208.,box.x))*(1.-smoothstep(123.,154.,box.y));
  rgb=mix(rgb,alt.sample(sm,uv).rgb,repair);
  float light=smoothstep(.54,.54+.32,a-.12*(uv.x-.5));
  float2 pix=uv*float2(1672.,941.);
  float nearHand=min(length((pix-float2(533,532))*float2(.69,1.)),length((pix-float2(1160,532))*float2(.69,1.)));
  float m=exp(-.000039*nearHand*nearHand);
  float wave=fract(2.5*a-1.82*abs(q.x-.5)+q.y*.53);
  float pulse=pow(wave,11.)*smoothstep(.081,.26,abs(q.x-.5));
  float3 dye=mix(float3(.24,.77,1.),float3(1.,.66,.24),light);
  float3 shade=rgb*mix(float3(.85,.89,1.),float3(1.17,1.,.86),light);
  shade+=dye*(.28*pulse+.13*fx.y*m)*smoothstep(.22,.74,rgb.b);
  if(f.k<34.5){
   float mask=smoothstep(.12,.36,abs(q.x-.5));
   c.rgb=shade*(.86-.52*mask+.18*m);
  }else{
   float mask=smoothstep(392.,448.,pix.y)*(1.-smoothstep(604.,641.,pix.y));
   float x=abs(pix.x-844.);
   mask*=smoothstep(122.,158.,x)*(1.-smoothstep(484.,522.,x));
   c.a*=mask*smoothstep(.305,.59,max(rgb.g,rgb.r));
   c.rgb=shade;
  }
  break;
 }

 case 1:c.a*=atlas.sample(sm,q).r;break;
 case 2:c.a*=saturate((1-d)/max(.001f,fwidth(d)));break;
 case 3:c.a*=pow(saturate(1-d),3.f);break;
 case 4:c.rgb*=art.sample(sm,q).rgb;break;
 case 5:c.a*=badge.sample(sm,q).a;break;
 case 6:c.a*=saturate(1-abs(q.y));break;
 case 7:c.a*=1-q.y;break;
 case 8:c.a*=smoothstep(0.f,1.f,q.y);break;
 case 9:c.a*=smoothstep(0.f,1.f,q.x);break;
 case 10:c.a*=smoothstep(1.f,0.f,q.x);break;
 case 16:c.a*=smoothstep(.0,.76,q.y)*(1.-smoothstep(.46,1.,q.x));break;
 case 17:{
  // Preserve the original scene under the incoming tiles. Each row
  // picks up light from the last chord at the keys.
  float a=fx.x-23.48;
  float2 grid=floor(q*float2(96,54));
  float h=fract(sin(dot(grid,float2(17.31,33.39)))*5377.);
  float d=length((q-float2(.43,.46))*float2(1.77,1));
  float v=a-d*.35-h*.21;
  c.rgb=original.sample(sm,q).rgb;
  c.rgb+=float3(.11,.32,.54)*exp(-90.*(v-.17)*(v-.17));
  c.a*=smoothstep(.0,.48,v);
  break;
 }
 case 18:{
  float2 z=float2(1.14,1.14*2560./1080.);
  c.rgb*=closeup.sample(sm,(q+(z-1.)*float2(.84,.798))/z).rgb;
  break;
 }
 case 19:case 20:{
  // A travelling light catches the painted highlights on the sleeve and wings.
  bool hand=f.k<19.5;
  float2 origin=hand?float2(.684,.465):float2(.538,.398);
  float age=hand?(fx.x>190.?fx.x-191.186:fx.x-63.0):fx.x-125.538;
  float2 v=(q-origin)*float2(1.778,1.);
  float r=length(v);
  float phase=hand?fract(age*.69)*1.75:(age-2.10)*2.1;
  float wave=exp(-120.*(r-phase)*(r-phase));
  float3 base=art.sample(sm,q).rgb;
  float shine=smoothstep(.21,.78,base.b);
  float intensity=hand?.37:.56;
  c.rgb=base*(.93+.07*cos(8.*r-4.*age))+
    wave*intensity*(.12+.88*shine)*(hand?float3(1.,.78,.43):float3(.52,.78,1.));
  break;
 }
 case 21:{
  // Wind across the lake. Restrict reflections to the water below the shore.
  float a=fx.x-199.136;
  float y=q.y-.762;
  float mask=smoothstep(.0,.045,y)*smoothstep(.52,.88,q.x);
  float r=length(float2((q.x-.702)*1.78,(q.y-.779)*6.));
  float ripple=sin(91.*r-6.*a+sin(q.y*255.+a));
  float cap=sin(q.y*390.+a*3.+2.*sin(q.x*31.+a));
  float2 uv=q+mask*float2(.004*ripple+.003*cap,.0017*cap);
  float3 base=art.sample(sm,uv).rgb;
  c.rgb=base+mask*pow(max(0.,ripple*cap),3.)*float3(.26,.38,.47);
  break;
 }
 case 13:{
  float a=fx.x-16.79;
  float edge=a*1.6-.63*q.x-.45*q.y;
  c.rgb*=vision.sample(sm,q).rgb;
  c.a*=smoothstep(.0,.35,edge);
  break;
 }
 // Rounded glass surface, defined in pixel coordinates relative to its centre.
 case 14:case 15:{
  float2 size=.5/fwidth(q);
  float2 b=(abs(q-.5)*2.-1.)*size+32.;
  float sd=length(max(b,0.))+min(max(b.x,b.y),0.)-32.;
  float g=pow(1.-q.y,3.)*.23+.1*q.x;
  float rim=1.-smoothstep(.0,2.,abs(sd+1.));
  if(f.k<14.5)c.rgb=mix(float3(.055,.055,.14),c.rgb,.13+g+.42*rim);
  else c.rgb=mix(c.rgb,float3(1.),.16+g+rim*.25);
  c.a*=1.-smoothstep(-1.,.5,sd);
  break;
 }
 case 12:{
  float a=badge.sample(sm,q).a;
  float2 e=float2(.024,0);
  float dx=badge.sample(sm,q-e).a-badge.sample(sm,q+e).a;
  float dy=badge.sample(sm,q-e.yx).a-badge.sample(sm,q+e.yx).a;
  float h=dot(normalize(float3(dx,dy,.48)),normalize(float3(.43,-.82,.41)));
  float k=.23+.10*sin(q.y*19+q.x*12)+.27*max(0.f,h)+.44*pow(max(0.f,h),8.f);
  c.rgb=float3(k*.93,k*.98,k*1.08+.062);
  c.a*=a;
  break;
 }
 case 11:c.a*=saturate((1-abs(q.y))*3);break;
 }
 return c;
}
float rand2(float2 p){float3 a=fract(float3(p.xyx)*float3(.1031,.1030,.0973));a+=dot(a,a.yzx+33.33);return fract((a.x+a.y)*a.z);}
kernel void finish(texture2d<float,access::sample> frame [[texture(0)]], texture2d<float,access::write> out [[texture(1)]],constant float4 &par [[buffer(0)]],constant float4 &env [[buffer(1)]],uint2 id [[thread_position_in_grid]]){
 float2 p=(float2(id)+.5)/float2(1920,1080);float t=par.x,g=par.y;
 if(par.w<0){out.write(frame.sample(sm,p),id);return;}
 float n=rand2(float2(floor(id.y/13.),floor(t*22)));
 // Reduce horizontal tearing only inside the lyric strip and along the lower HUD.
 float row=float(id.y);
 if((t>=47.502&&t<51.193)||(t>=162.462&&t<177.076))
   g*=1.-.88*smoothstep(720.,838.,row);
 if(t>=147.49&&t<158.73)
   g*=1.-.91*smoothstep(884.,947.,row);
 float off=(n-.75)*step(.75,n)*g*.26;
 p.x+=off;
 // Film coordinates are fixed to the impact, with irregular radial fractures.
 bool last=t>=161.414;
 float4 snd=env;
 float split=0.,seam=0.,shine=0.;
 float3 glassLight=float3(0.);
 if((t>=155.23&&t<158.73)||(t>=161.85&&t<163.1)){
  float2 origin=last?float2(612.,601.):float2(1062.,294.);
  float2 v=p*float2(1920,1080)-origin;
  float r=length(v);
  float ang=atan2(v.y,v.x);
  float force=0.;
  if(last)force=.09*smoothstep(161.85,161.96,t)+.21*smoothstep(162.14,162.28,t)+.28*smoothstep(162.42,162.53,t)+.42*smoothstep(162.63,162.73,t);
  else for(int b=0;b<8;b++){float start=155.24+.46154*b;force+=(.09+.01*b)*smoothstep(start,start+.134,t);}
  float drop=last?smoothstep(162.63,162.92,t):smoothstep(158.46,158.73,t);
  float live=1.-smoothstep(.22,1.,drop);
  float vibration=(.35*snd.x+.22*snd.z+.17*snd.y)*live;
  if(last&&t>=162.462)vibration*=1.-.86*smoothstep(744.,846.,row);
  float k=last?1.:smoothstep(149.35,155.,t);
  float2 jerk=float2(sin(t*113.),cos(t*91.));
  p=.5+(p-.5)*(1.-.024*vibration*k)+jerk*float2(.004,.006)*vibration*k;
  if(force>0.&&live>0.){
   float sector=(ang+3.141593)*3.8197186;
   float grain=rand2(floor(v/4.))-.5;
   float near=2000.,dx=0.,key=0.,panel=0.;
   // Piecewise crack paths bend independently at successive distances.
   for(int j=-1;j<=1;j++){
    float h=floor(sector)+j;
    float n=fract(h/24.)*24.;
    float salt=rand2(float2(n,27.));
    float a=r/43.;
    float kink=mix(rand2(float2(n,floor(a))),rand2(float2(n,floor(a)+1.)),fract(a))-.5;
    float ray=h+.12+.75*salt+.16*sin(r*.009+n*6.);
    float dd=(sector-ray)*r*.261799+kink*(3.+min(19.,r*.044))+1.6*grain;
    if(dd>0.)panel=n;
    float len=smoothstep(.68*salt,.68*salt+.24,force)*sqrt(force)*(287.+1330.*rand2(float2(n,76.)));
    float dist=abs(dd)+max(0.,r-len)*.095;
    if(dist<near){near=dist;dx=dd;key=n;}
    // Tapering splinters branch away, then terminate inside the pane.
    float start=63.+salt*222.;if(len<start)start=2000.;
    float branch=abs(dd-(r-start)*(.32+salt*.51))+max(0.,max(start-r,r-min(len,start+104.+173.*salt)))*.26;
    if(branch<near){near=branch;dx=dd-(r-start)*(.32+salt*.51);key=n+.5;}
   }
   {
   // Each impact sends a decaying wave across the glass.
   float waveAge=t-r*.000090;
   // Keep every low hit distinct. A new wave overtakes the last as the tempo tightens.
   float4 delay=waveAge-float4(161.86,162.145,162.425,162.65);
   float4 gain=float4(.94,1.23,1.56,2.13);
   if(!last){
    bool late=t>=156.985;
    delay=waveAge-(late?float4(157.115,157.58,158.035,158.495):float4(155.26,155.72,156.19,156.655));
    gain=late?float4(.86,1.,1.12,1.27):float4(.33,.45,.58,.72);
   }
   float4 impact=step(float4(0.),delay)*exp(-max(delay,float4(0.))*(last?9.2:10.4))*gain;
   float drive=dot(impact,float4(1.));
   float2 normal=float2(cos(ang),sin(ang)),side=float2(-normal.y,normal.x);
   // Short angular cross fractures form irregular shards near the impact.
   float cell=0.;
   for(int j=0;j<4;j++){
    float pick=rand2(float2(panel,53.+j));
    float radius=(48.+j*(62.+31.*j))*(.67+.71*pick);
    float crossD=r-radius+(fract((sector-panel+2.)/24.)*24.-2.7)*radius*(.22-.5*pick)+grain*1.6;
    if(crossD>0.)cell+=1.;
    if(pick>.17&&force>.19+pick*.34&&abs(crossD)<near&&r<force*890.){
     dx=crossD;near=abs(dx);key=pick*22.;
    }
   }
   panel+=cell*24.;
   float seed2=rand2(float2(panel,37.));
   float swing=dot(impact,cos(delay*(93.+seed2*31.)+.8*seed2));
   float kick=dot(impact,sin(delay*107.));
   float safe=1.-smoothstep(last?740.:625.,last?845.:784.,float(id.y));
   float activePane=(last?.70:.56)*live*smoothstep(0.,.22,force)*(.08+.92*safe);
   float facet=smoothstep(.0,.8,force)*activePane*smoothstep(11.,78.,r)*(1.-smoothstep(672.,1660.,r));
   float2 travel=normal*(swing*(13.+seed2*49.)+drop*seed2*(last?181.:102.))+side*(kick*41.*(seed2-.48));
   float2 recoil=float2(20.*kick,15.*swing);
   p+=activePane*((.5-p)*drive*.053+recoil/float2(1920.,1080.));
   // Rotate each piece about its own corner and open a dark gap on the release.
   float hinge=(seed2-.48)*(.145*swing+.34*drop);
   travel+=side*hinge*min(r,498.);
   p-=facet*travel/float2(1920.,1080.);
   float gap=facet*(drive*.92+drop*3.6)*seed2;
   near=max(0.,near-gap);
   float bevel=exp(-near*.32);
   float glint=pow(max(0.,cos(seed2*19.+swing*2.8+r*.003)),12.);
   float edge=facet*smoothstep(32.,114.+65.*seed2,r)*(.34+.66*seed2)*(.39+min(1.28,drive)+.41*snd.z);
   float2 prism=side*(1.+bevel*6.)*(.4+drive)*facet/float2(1920.,1080.);
   float3 reflected=frame.sample(sm,p+side*(.026+.056*seed2)).rgb;
   glassLight=reflected*edge*(bevel*.71+glint*.34)+float3(.65,.87,1.)*edge*(bevel*.47+.18*glint);
   glassLight.rb+=float2(frame.sample(sm,p+prism).r-frame.sample(sm,p).r,frame.sample(sm,p-prism).b-frame.sample(sm,p).b)*.64;
   }
   float field=.82*(1.-.84*smoothstep(last?748.:651.,last?848.:798.,float(id.y)))*smoothstep(19.,69.,r)*live*smoothstep(0.,.12,force);
   float seed=rand2(float2(panel,8.));
   float width=(.38+1.06*rand2(float2(key,12.)))*(1.+1.3*drop);
   split=field*(1.-smoothstep(width,width+1.36,near));
   seam=field*(1.-smoothstep(.05,1.08,abs(near-width-.71)))*(.18+.67*step(0.,dx));
   shine=exp(-near*.26)*field*(.19+.65*snd.z)*(.5+.5*sin(.055*r-26.*t+key));
   float moving=field*force*(.22+vibration*.66+drop*4.)*smoothstep(.18,.67,seed);
   float2 axis=float2(cos(ang),sin(ang));
   p-=moving*(axis*(.008+.024*drop)+axis.yx*float2(1,-1)*.014*(seed-.45));
   p+=float2(-axis.y,axis.x)*sign(dx)*exp(-near*.12)*field*.004;
  }
 }
 // Fractured picture and lettering move together on the final two retries.
 if(t>=156.98&&t<158.735){
  float2 res=float2(1920.,1080.),delta=float2(id)-float2(1062.,294.);
  float radius=length(delta);
  float2 radial=delta/max(1.,radius);
  float2 side=float2(radial.y,-radial.x);
  float4 age=t-float4(157.105,157.56,158.018,158.46)-radius*.000048;
  float4 ev=smoothstep(float4(0.),float4(.044),age)*exp(-max(age,0.)*7.);
  float punch=dot(ev,float4(.47,.74,1.03,1.55));
  float fracture=smoothstep(157.04,158.44,t);
  float depart=smoothstep(158.47,158.75,t);
  float amp=(.33*fracture+punch+1.35*depart)*(1.-.69*smoothstep(832.,990.,row));
  float2 coord=delta/float2(215.,153.);
  float first=99.,second=99.;float2 site=0.,next=0.;
  for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
   float2 cell=floor(coord)+float2(i,j);
   float2 pt=cell+.09+.82*float2(rand2(cell+15.),rand2(cell+32.));
   float d=dot(pt-coord,pt-coord);
   if(d<first){second=first;next=site;first=d;site=pt;}
   else if(d<second){second=d;next=pt;}
  }
  float seed=rand2(floor(site)+21.);
  float dist=83.*(second-first)/max(.02,length(next-site));
  float amount=amp*smoothstep(.02,.74,fracture+seed*.51)*smoothstep(45.,310.,radius);
  float2 slide=(radial*(.028*radius+seed*63.)+side*(seed-.5)*101.)*amount;
  float2 local=(coord-site)*float2(215.,153.);
  slide+=float2(-local.y,local.x)*(seed-.5)*amount*.61;
  p-=slide/res;
  float width=amount*(1.8+seed*6.);
  float edge=exp(-abs(dist-width)*.9)*min(1.,amount*1.8);
  split=max(split,min(1.,amount*2.)*(1.-smoothstep(width,width+1.,dist)));
  glassLight+=edge*mix(float3(1.,.26,.27),float3(.6,.86,1.),seed);
  float blur=min(1.,amount*.75);
  float3 streak=0.;
  for(int i=1;i<=5;i++)streak+=frame.sample(sm,p+slide/res*(float(i)*.058)).rgb;
  float3 solid=frame.sample(sm,p).rgb;
  glassLight+=(streak*.2-solid)*blur*.64*(1.-split);
  glassLight.r+=(frame.sample(sm,p+side*amount*.003).r-solid.r)*.72*(1.-split);
  glassLight.b+=(frame.sample(sm,p-side*amount*.003).b-solid.b)*.72*(1.-split);
 }
 float3 rgb=frame.sample(sm,p).rgb;
 if(g>.001){float2 h=float2(g*.009,0);rgb.r=frame.sample(sm,p+h).r;rgb.b=frame.sample(sm,p-h).b;}
 rgb=mix(rgb,float3(.044,.006,.029),split)+glassLight+seam*float3(.74,.73,.86)+shine*float3(.74,.31,.36);
 float2 v=(p-.5);
 float grain=rand2(float2(id)+floor(t*24)*13);
 rgb=rgb*(1-.53*dot(v,v))+(grain-.5)*.027;
 rgb=mix(rgb,float3(dot(rgb,float3(.29,.58,.13)))*float3(.8,.87,1),par.z);
 out.write(float4(saturate(rgb)*par.w,1),id);
}
