#import <Metal/Metal.h>
#import <ImageIO/ImageIO.h>
#include <algorithm>
#include <cmath>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#include <map>
#include <codecvt>
#include <locale>
#include <filesystem>
using namespace std;
using S=string;
constexpr float tau=2*M_PI;
float sat(float a){return clamp(a,0.f,1.f);}
float frac(float a){return a-floor(a);}
float ease(float a){a=sat(a);return a*a*(3-2*a);}
float pop(float a){return 1-pow(1-sat(a),4);}
float rnd(unsigned a){a=(a^61)^(a>>16);a*=9;a^=a>>4;a*=0x27d4eb2d;a^=a>>15;return a/4294967296.f;}
struct P{
 float x,y;
 P operator+(P b)const{return{x+b.x,y+b.y};}
 P operator-(P b)const{return{x-b.x,y-b.y};}
 P operator*(float b)const{return{x*b,y*b};}
 P rot(float a)const{return{x*cos(a)-y*sin(a),x*sin(a)+y*cos(a)};}
};
P pol(float r,float a){return{r*cos(a),r*sin(a)};}
P C{960,540};
struct Col{
 float r,g,b,a;
 Col(unsigned n,float f=1):r((n>>16)/255.f),g((n>>8&255)/255.f),b((n&255)/255.f),a(f){}
 Col operator*(float m) const {auto c=*this;c.a*=m;return c;}
};
Col white=0xfffaff,ice=0x74ecff,pink=0xff3079,red=0xff354c,ink=0x070611,blue=0x9085ff,gold=0xffd5aa;
struct V{P p,q;Col c;float k;};
vector<V> v;
float alpha=1;
void quad(P a,P b,P c,P d,Col col,float k=0,P u={0,0},P w={1,1}){
 if(col.a*alpha<=.001)return;
 col.a*=alpha;V i{a,u,col,k},j{b,{w.x,u.y},col,k},l{c,w,col,k},m{d,{u.x,w.y},col,k};
 v.insert(v.end(),{i,j,l,i,l,m});
}
void rect(float x,float y,float w,float h,Col c,int k=0,P a={0,0},P b={1,1}){
 quad({x,y},{x+w,y},{x+w,y+h},{x,y+h},c,k,a,b);
}
void fill(Col c){rect(0,0,1920,1080,c);}
void line(P a,P b,float w,Col c){
 P l=b-a;float d=hypot(l.x,l.y);if(d<.01)return;P n=P{-l.y,l.x}*((w*.5f+.78f)/d);
 quad(a+n,b+n,b-n,a-n,c*min(w,1.f),11,{-1,-1},{1,1});
}
void box(float x,float y,float w,float h,Col c,float s=1){
 line({x,y},{x+w,y},s,c);line({x,y+h},{x+w,y+h},s,c);line({x,y},{x,y+h},s,c);line({x+w,y},{x+w,y+h},s,c);
}
void dot(P a,float r,Col c,int k=2){rect(a.x-r,a.y-r,2*r,2*r,c,k,{-1,-1},{1,1});}
void glow(P a,float r,Col c){dot(a,r,c,3);}
void arc(P o,float r,Col c,float w=1,float start=0,float len=tau,float h=1,float rot=0){
 int steps=max(4,int(abs(len)*sqrt(r)*1.7));P b;
 for(int j=0;j<=steps;j++){auto p=pol(r,start+len*j/steps);p.y*=h;p=o+p.rot(rot);if(j)line(b,p,w,c);b=p;}
}
void star(P o,float r,Col c,float theta=0){
 glow(o,r*3,c*.55);for(int i=0;i<4;i++){
 float a=theta+i*M_PI/2;P end=o+pol(r,a),side=pol(r*.105,a+M_PI/2);
 quad(o-side,end,o+side,o,c);
 }dot(o,r*.12,white*c.a);
}
struct Glyph{float x,y,w,h,l,t,len,em;};map<int,Glyph> glyphs;
map<S,u32string> strs;
const u32string& chars(const S&s){auto it=strs.find(s);if(it!=strs.end())return it->second;return strs[s]=wstring_convert<codecvt_utf8<char32_t>,char32_t>().from_bytes(s);}
Glyph &gly(int id,char32_t c){return glyphs.at((c>=0x3000?7:c>127?4:id)*100000+c);}
float width(const S&s,int id,float z,float gap=0){
 float w=0;for(auto c:chars(s)){auto &g=gly(id,c);w+=z*g.len/g.em+gap;}return w-gap;
}
void txt(const S&s,P o,int id,float z,Col c=white,float align=.5,float gap=0,float appear=1,float ang=0){
 if(c.a*alpha<.002)return;auto &str=chars(s);float start=-align*width(s,id,z,gap);
 int i=0;
 for(auto ch:str){
  Glyph &g=gly(id,ch);float scale=z/g.em;
  float a=pop(appear*(str.size()+3)-i++);
  if(a>.001&&ch!=' '){
   float x=start+g.l*scale,y=g.t*scale+(1-a)*z*.33f,w=g.w*scale,h=g.h*scale;
   auto point=[&](float x,float y){return o+P{x,y}.rot(ang);};
   quad(point(x,y),point(x+w,y),point(x+w,y+h),point(x,y+h),c*a,1,P{g.x,g.y}*(1.f/4096),P{g.x+g.w,g.y+g.h}*(1.f/4096));
  }
  start+=g.len*scale+gap;
 }
}
S num(int i,int n=2){char s[40];snprintf(s,40,"%0*d",n,i);return s;}
struct Caption{float a,b;bool key;S en,zh;};
vector<Caption> caps;
float song[12716][4],pulse,treble;
float spectrum[12720][48],*spec,t,beat,hit,glitch,mono,opacity;
int idx,photo;
id<MTLTexture> imgs[36],atlas,badge;
id<MTLDevice> dev;
id<MTLTexture> texture(int w=1920,int h=1080,MTLPixelFormat fmt=MTLPixelFormatRGBA8Unorm){
 auto d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:w height:h mipmapped:NO];
 d.usage=MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite|MTLTextureUsageRenderTarget;
 d.storageMode=MTLStorageModeShared;
 return [dev newTextureWithDescriptor:d];
}
id<MTLTexture> loadArt(S path){
 auto source=CGImageSourceCreateWithURL((__bridge CFURLRef)[NSURL fileURLWithPath:@(path.c_str())],nil);
 if(!source){fprintf(stderr,"Missing %s\n",path.c_str());exit(1);}
 auto im=CGImageSourceCreateImageAtIndex(source,0,nil);
 int w=CGImageGetWidth(im),h=CGImageGetHeight(im);auto tx=texture(w,h);vector<char>b(w*h*4);
 auto cs=CGColorSpaceCreateDeviceRGB();auto ct=CGBitmapContextCreate(b.data(),w,h,8,4*w,cs,kCGImageAlphaPremultipliedLast);CGContextDrawImage(ct,CGRectMake(0,0,w,h),im);
 [tx replaceRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0 withBytes:b.data() bytesPerRow:4*w];
 CFRelease(ct);CFRelease(cs);CFRelease(im);CFRelease(source);return tx;
}
void init(){
 imgs[0]=texture();
 badge=loadArt(".work/logo.png");
 imgs[1]=loadArt("assets/image/piano-portrait-wings.jpg");
 imgs[3]=loadArt("assets/image/piano-profile-brooch.png");
 imgs[4]=loadArt("assets/image/piano-flying-sheets.png");
 imgs[5]=loadArt("assets/image/piano-side-light.png");
 imgs[7]=loadArt("assets/image/piano-water-reflection.png");
 imgs[8]=loadArt("assets/image/piano-diagonal-flight.jpg");
 imgs[9]=loadArt("assets/image/piano-starlit-stage.png");
 imgs[12]=loadArt("assets/image/fingertip-orbit.png");
 imgs[13]=loadArt("assets/image/open-palm-constellation.png");
 imgs[16]=loadArt("assets/image/wings-protect-light.png");
 imgs[17]=loadArt("assets/image/scan-voice-vision.png");
 imgs[18]=loadArt("assets/image/rain-train-window.png");
 imgs[19]=loadArt("assets/image/shattered-crimson-eye.png");
 imgs[20]=loadArt("assets/image/moonlake-red-thread.png");
 imgs[24]=loadArt("assets/image/library-opening-book.png");
 imgs[25]=loadArt("assets/image/causeway-of-lanterns.png");
 imgs[26]=loadArt("assets/image/throne-starlight.png");
 imgs[27]=loadArt("assets/image/gate-blood-moon.png");
 imgs[28]=loadArt("assets/image/verdict-hypercube.png");
 imgs[29]=loadArt("assets/image/library-last-line.png");
 imgs[30]=loadArt("assets/image/crimson-dragon-piano.png");
 imgs[31]=loadArt("assets/image/farewell-single-tear.png");
 imgs[32]=loadArt("assets/image/clock-modern-skyline.png");
 imgs[33]=loadArt("assets/image/clock-ancient-temple.png");
 imgs[34]=loadArt("assets/image/pianist-frontal.png");
 imgs[35]=loadArt("assets/image/pianist-fingering-detail.png");
 atlas=texture(4096,4096,MTLPixelFormatR8Unorm);NSData*d=[NSData dataWithContentsOfFile:@".work/atlas"];
 [atlas replaceRegion:MTLRegionMake2D(0,0,4096,4096) mipmapLevel:0 withBytes:d.bytes bytesPerRow:4096];
 ifstream meta(".work/metrics");Glyph g;int typ,ch;
 while(meta>>typ>>ch>>g.x>>g.y>>g.w>>g.h>>g.l>>g.t>>g.len>>g.em)glyphs[typ*100000+ch]=g;
 ifstream(".work/spec",ios::binary).read((char*)spectrum,sizeof spectrum);
 ifstream subs(".work/tracks");S row;while(getline(subs,row)){istringstream ss(row);S a,b,k,en,zh;getline(ss,a,'|');getline(ss,b,'|');getline(ss,k,'|');getline(ss,en,'|');getline(ss,zh);caps.push_back({stof(a),stof(b),k=="1",en,zh});}
}
#include "scenes.h"
#include "cut.h"
int main(int argc,char **argv){@autoreleasepool{
 ifstream(".work/beat",ios::binary).read((char*)song,sizeof song);dev=MTLCreateSystemDefaultDevice();init();
 NSError*e=nil;
 auto lib=[dev newLibraryWithSource:[NSString stringWithContentsOfFile:@"src/anim.metal" encoding:NSUTF8StringEncoding error:nil] options:nil error:&e];if(!lib){NSLog(@"%@",e);return 1;}
 auto q=[dev newCommandQueue];
 auto desc=[MTLRenderPipelineDescriptor new];desc.vertexFunction=[lib newFunctionWithName:@"vert"];desc.fragmentFunction=[lib newFunctionWithName:@"paint"];
 auto a=desc.colorAttachments[0];a.pixelFormat=MTLPixelFormatRGBA8Unorm;a.blendingEnabled=YES;a.sourceRGBBlendFactor=MTLBlendFactorSourceAlpha;a.destinationRGBBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
 auto pipeline=[dev newRenderPipelineStateWithDescriptor:desc error:&e];
 auto post=[dev newComputePipelineStateWithFunction:[lib newFunctionWithName:@"finish"] error:&e];
 if(!post||!pipeline){NSLog(@"%@",e);return 1;}
 auto frame=texture();auto output=texture(1920,1080,MTLPixelFormatBGRA8Unorm);
 vector<char>buf(1920*1080*4);v.reserve(300000);
 if(argc<4||caps.size()!=129||!dev)return 2;
 int begin=atoi(argv[1]),end=atoi(argv[2]),stride=atoi(argv[3]);
 FILE* src=nullptr;
 if(begin<1773&&end>1408&&stride==1){
 S command="ffmpeg -loglevel error -ss "+to_string(begin/60.)+" -i ../本地素材/video/white-dragon-pv-v15.mp4 -an -frames:v "+to_string(min(1800,end)-begin)+" -pix_fmt rgba -f rawvideo -";src=popen(command.c_str(),"r");
 }
 vector<int> frames;
 if(argc>4){for(int j=4;j<argc;j++)frames.push_back(round(atof(argv[j])*60));}
 else for(int n=begin;n<end;n+=stride)frames.push_back(n);
 for(int n:frames)@autoreleasepool{
  if(src&&n<1800){if(fread(buf.data(),1,buf.size(),src)!=buf.size())return 1;if(n<=1748)[imgs[0] replaceRegion:MTLRegionMake2D(0,0,1920,1080) mipmapLevel:0 withBytes:buf.data() bytesPerRow:7680];}
  if(n%600==0)fprintf(stderr,"frame %d\n",n);
  t=n/60.f;beat=(t-.174f)*130/60;hit=exp(-frac(beat)*6);pulse=song[n][3];treble=song[n][2];idx=0;while(idx<128&&t>=caps[idx+1].a)idx++;spec=spectrum[n];photo=0;glitch=mono=0;alpha=opacity=1;v.clear();board();
  auto cb=[q commandBuffer];auto rp=[MTLRenderPassDescriptor renderPassDescriptor];auto dest=rp.colorAttachments[0];dest.texture=frame;dest.loadAction=MTLLoadActionClear;dest.storeAction=MTLStoreActionStore;dest.clearColor=MTLClearColorMake(.023,.019,.053,1);
  auto enc=[cb renderCommandEncoderWithDescriptor:rp];[enc setRenderPipelineState:pipeline];
  auto vb=[dev newBufferWithBytes:v.data() length:v.size()*sizeof(V) options:MTLResourceStorageModeShared];[enc setVertexBuffer:vb offset:0 atIndex:0];[enc setFragmentTexture:atlas atIndex:0];[enc setFragmentTexture:imgs[photo] atIndex:1];[enc setFragmentTexture:badge atIndex:2];[enc setFragmentTexture:imgs[0] atIndex:3];[enc setFragmentTexture:imgs[0] atIndex:4];[enc setFragmentTexture:imgs[3] atIndex:5];[enc setFragmentTexture:imgs[secondPhoto] atIndex:6];float fx[]={t,hit,beat,0};[enc setFragmentBytes:fx length:16 atIndex:0];[enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:v.size()];[enc endEncoding];
  auto ce=[cb computeCommandEncoder];[ce setComputePipelineState:post];float par[]={t,glitch,mono,opacity};[ce setBytes:song[n] length:16 atIndex:1];[ce setBytes:par length:16 atIndex:0];[ce setTexture:frame atIndex:0];[ce setTexture:output atIndex:1];[ce dispatchThreads:MTLSizeMake(1920,1080,1) threadsPerThreadgroup:MTLSizeMake(16,16,1)];[ce endEncoding];[cb commit];[cb waitUntilCompleted];if(cb.status==MTLCommandBufferStatusError){NSLog(@"%@",cb.error);return 1;}
  [output getBytes:buf.data() bytesPerRow:7680 fromRegion:MTLRegionMake2D(0,0,1920,1080) mipmapLevel:0];
  if(fwrite(buf.data(),1,buf.size(),stdout)!=buf.size())return 1;
 }
 if(src)pclose(src);
}}
