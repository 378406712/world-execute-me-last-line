#include <cmath>
#include <cstdio>
#include <algorithm>
#include <dispatch/dispatch.h>
using namespace std;
constexpr int W=1672,H=941;
using B=unsigned char;
B a[H][W][3],o[1080][1920][3];
float line[W],water[H][W],hair[H][W],mask[H][W],flare[H][W],spark[H][W];
float sq(float x){return x*x;}
float s(float x){x=clamp(x,0.f,1.f);return x*x*(3-2*x);}
float bell(float x,float y){return expf(-sq(x)-sq(y));}
#include <cstring>
#include "dust.h"
int main(){
// Render only the first closed GOP before the power transition.
if (fread(a,1,sizeof a,stdin)!=sizeof a) return 1;
for(int x=0;x<W;x++){
float peak=0;
for(int y=450;y<705&&x<1115;y++){
auto p=a[y][x];float v=p[0]-p[1];if(v>peak)peak=v,line[x]=y;}
if(x&&peak<45)line[x]=line[x-1];
}
for(int y=0;y<H;y++)for(int x=0;x<W;x++){
float r=hypotf(x-1120,(y-744)*9);
water[y][x]=s((y-763)/45.f)*3+s((y-682)/40.f)*s((r-326)/120)*1.6;
hair[y][x]=bell((x-1090)/145.f,(y-373)/54.f)*s((y-285)/40.f)*s((436-y)/40.f);
float u=x-1115,v=y-451;
flare[y][x]=bell(u/74,v/74)+1.2*bell(u/4,v/98)+bell(u/131,v/3);
}
prepare();
int stars[][2]={{606,111},{808,38},{195,17},{108,797},{778,688},{102,722},{1106,251},{1578,611},{751,224},{293,941},{415,144},{549,830},{846,165}};
for(int n=0;n<250;n++){
float t=n/60.f,life=s(t/.55),push=.24*t/4.28+.76*s((t-3.65)/.63);
scatter(t);
float zoom=1+.25*push+.39*s((t-4.28)/.54);
float flash=bell((t-4.28)/.085,0),power=s((t-3.815)/.465);
float pulse=bell((t-1.97)/.095,0)+bell((t-2.43)/.095,0);
float rad=187*(1-powf(1-s((t-4.28)/.32),2));

for(auto &pt:stars){
int X=pt[0],Y=pt[1];float f=life*powf(.5+.5*sinf(4.7*t+X),5);
for(int y=max(0,Y-20);y<min(H,Y+21);y++)for(int x=X-20;x<=X+20;x++)
spark[y][x]=f*(68*bell((x-X)/6.f,(y-Y)/6.f)+130*(bell((x-X)/1.1,(y-Y)/13.f)+bell((x-X)/13.f,(y-Y)/1.1)));}
dispatch_apply(1080,dispatch_get_global_queue(0,0),^(size_t j){
float Y=(j+.5f-540)*H/1080.f/zoom+470+push*4.00;
for(int i=0;i<1920;i++){
float X=(i+.5f-960)*W/1920.f/zoom+835.5+push*7.80;
int x=X+.5,y=Y+.5;
float dx=0,dy=0;
if(water[y][x]&&life){
float r=sqrtf(sq(X-1140)+sq((Y-745)*8));
dx=life*water[y][x]*sinf(.14*Y+X*.013-2.7*t);
dy=life*water[y][x]*.46*sinf(.066*r-4*t);}
if(hair[y][x]&&life)dy+=life*hair[y][x]*4.4*sinf(X*.025-t*3+Y*.031);
float U=clamp(X+dx,0.f,W-1.01f),V=clamp(Y+dy,0.f,H-1.01f);
int l=U,k=V;U-=l;V-=k;
float glow=0,py=float(j)-507,px=i-1350,r=hypotf(px,py);

float light=(flash*295+power*105)*flare[y][x]+spark[y][x];
float straight=s((t-4.27)/.32),wire=0;
if(x<1115){
float h=Y-line[x];
if(abs(h)<50){
glow=pulse*83*bell(h/9,0);
for(float start:{2.90f,3.36f,3.815f}){
float d=(t-start)*2420-X;
if(abs(d)<380)glow+=158*bell(d/132,h/12)+246*bell(d/31,h/3);
}}
float target=728+max(0,900-i)*.235;
float dywire=j-((1-straight)*((line[x]-470-push*4)*zoom*1080/H+539.5)+straight*target);
if(abs(dywire)<65)wire=straight*(1-s((t-4.66)/.27))*s((1080-i)/36.f)*(193*bell(dywire/2,0)+54*bell(dywire/12,0));}
float ring=0;
if(t>=4.28&&r<330&&py>-.925*r){
float d=r-rad;ring=(1-s((t-4.64)/.33))*(220*bell(d/5,0)+100*bell(d/21,0));}
for(int c=0;c<3;c++){
float val=(1-V)*((1-U)*a[k][l][c]+U*a[k][l+1][c])+V*((1-U)*a[k+1][l][c]+U*a[k+1][l+1][c]);
float bg=(1-V)*((1-U)*sky[k][l][c]+U*sky[k][l+1][c])+V*((1-U)*sky[k+1][l][c]+U*sky[k+1][l+1][c]);
float f=s((t-2.67-(Y>460?.12:0)+.046*sinf(X*.057+Y*.083)+.035*cosf(Y*.12-X*.035))/.53);
// Use the original end-of-fade lake layer beneath the lower credit
// from the first frame. Keep the title fade, ripples and star particles.
if (Y>700) f=1.f;
val+=(bg-val)*f+dust[y][x]*(c==0?1:c==1?.85:.72);float hot=0;
float hue=c==0?1:c==1?.32:.58;
val+=hot*hue+light+glow*(.33+.67*hue);
val*=1-.86*s((t-4.28)/.34);

val+=(ring+wire)*hue+flash*(c==0?85:64)*bell(px/460,py/420);
o[j][i][c]=clamp(val+.5f,0.f,255.f);
}
}
});if (fwrite(o,1,sizeof o,stdout)!=sizeof o) return 1;}
}
