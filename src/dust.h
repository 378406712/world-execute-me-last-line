#include <vector>
#include <random>
float sky[H][W][3],dust[H][W];
struct Seed{int x,y; float start,dx,dy,len,f;};
vector<Seed> seeds;
void prepare(){
mt19937 gen(71);
auto rnd=[&](){return gen()/4294967296.f;};
for(int y=0;y<H;y++)for(int x=0;x<W;x++){
auto p=a[y][x];
for(int c=0;c<3;c++)sky[y][x][c]=p[c];
if(!((y>=321&&y<=456&&x>=76&&x<916)||(y>=260&&y<310&&x>=370&&x<600)||(y>=469&&y<=507&&x>=169&&x<839)||(y>=820&&y<=855&&x>=72&&x<422)))continue;
if(p[0]<59&&p[1]<69)continue;
int R=y>800?12:29;
for(int j=-R;j<=R;j++)for(int i=-R;i<=R;i++)
if(i*i+j*j<=R*R)mask[y+j][x+i]=1;
if(p[0]>123&&rnd()<.023)seeds.push_back({x,y,2.74f+.31f*rnd()+(y>460?.12f:0),-24+115*rnd(),28+120*rnd(),.43f+.55f*rnd(),40+146*rnd()});
}
vector<pair<int,int>> pts;
for(int y=1;y<H-1;y++)for(int x=1;x<W-1;x++)if(mask[y][x])pts.emplace_back(x,y);
for(auto [x,y]:pts)for(int c=0;c<3;c++)sky[y][x][c]=a[y>700?800:217][x][c];
for(int it=0;it<350;it++)for(auto [x,y]:pts)for(int c=0;c<3;c++){
float &v=sky[y][x][c];
v+=1.94f*(.25f*(sky[y-1][x][c]+sky[y+1][x][c]+sky[y][x-1][c]+sky[y][x+1][c])-v);}
}
void scatter(float t){
memset(dust,0,sizeof dust);
for(auto p:seeds){
float u=(t-p.start)/p.len;if(u<=0||u>=1)continue;
float X=p.x+p.dx*u*u+8*u*sinf(u*6+p.x),Y=p.y-p.dy*u;
float f=p.f*s(u*5)*(1-s((u-.28)/.72))*(.64+.36*cosf(12*u+p.y));
for(int y=int(Y)-8;y<=Y+8;y++)for(int x=int(X)-8;x<=X+8;x++){
float r=sq(x-X)+sq(y-Y);
dust[y][x]+=f*(expf(-r/1.45)+.16*expf(-r/16));}}
}
