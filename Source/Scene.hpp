// SPDX-License-Identifier: MIT
#pragma once
#include <bgfx/bgfx.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>
#include <mutex>
#include "Shaders.h"

namespace cuero {
constexpr int W=604,H=376;
struct Vertex {float x,y,z;uint32_t color;};
struct Instrument {
    float r=1,h=5,belly=1.15,force=0,time=10,pos=.6,tilt=.25,dist=20,axis=20;
    float hz=249,decay=.62,pressure=0,cup=.45,span=.5;
    unsigned rgb=0xdf8836;
    int art=0,wood=0,skin=0,mic=0;
    bool left=false;
};
struct Pose {
    Instrument drums[7];
    int count=3,selected=0,mode=0;
    float yaw=-.08f,pitch=.47f,zoom=1;
    bool vibrate=true,focus=false,hands=true,mics=true;
    void resetView(){yaw=-.08f;pitch=.47f;zoom=1;}
};
struct Mesh {
    std::vector<Vertex> triangles;
    std::vector<signed char> ids;
    int articulation(unsigned i)const{return ids[i/3];}
    struct V {
        float x,y,z;
        V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
        V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
        V operator*(float t)const{return {x*t,y*t,z*t};}
        V cross(V b)const{return {y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
        V unit()const{return *this*(1/sqrtf(x*x+y*y+z*z+1e-12f));}
    };
    static constexpr float tau=6.2831853f;
    static V polar(float r,float a,float y){return {r*cosf(a),y,r*sinf(a)};}
    int tag=0;
    float ca,sa,cp,sp,scale,fit;
    V offset;
    static unsigned color(unsigned rgb,float l,float shine=0){
        auto channel=[&](unsigned v){return unsigned(std::clamp((v&255)*l+shine,0.f,255.f));};
        return 0xff000000u|channel(rgb>>16)|(channel(rgb>>8)<<8)|(channel(rgb)<<16);
    }
    Vertex point(V p,unsigned rgb){
        p=p+offset;
        float u=ca*p.x+sa*p.z,v=ca*p.z-sa*p.x;
        float y=p.y*cp-v*sp,z=p.y*sp+v*cp;
        float s=scale/(1-.037f*z*fit);
        return {u*s,(y-.10f)*s,.5f-.081f*z*fit,rgb};
    }
    void quad(Vertex a,Vertex b,Vertex c,Vertex d){
        triangles.insert(triangles.end(),{a,b,c,a,c,d});ids.push_back(tag);ids.push_back(tag);
    }
    float light(float angle){return .56f+.32f*sinf(angle-1.f*atan2f(sa,ca)-.59f)+.16f*cosf(3*angle+.4f);}
    float shine(float angle){return powf(std::max(0.f,sinf(angle-.38f)),26);}
    void band(float y,float end,float r,float top,unsigned rgb,float bright=1,int slices=48){
        auto node=[&](int i,float radius,float h,float l){
            float a=tau*i/slices;
            return point(polar(radius,a,h),color(rgb,l*light(a),bright*(35+96*shine(a)+39*sinf(6*a))));
        };
        for(int i=0;i<slices;i++)
            quad(node(i,r,y,.59),node(i+1,r,y,.59),node(i+1,top,end,1.17),node(i,top,end,1.17));
    }
    void tube(V a,V b,float r,float r2,unsigned rgb,int n=8,float glint=1){
        V dir=(b-a).unit();
        V u=dir.cross(fabsf(dir.y)<.85f?V{0,1,0}:V{1,0,0}).unit(),v=dir.cross(u);
        auto end=[&](V p,float radius,float t){
            V normal=u*cosf(t)+v*sinf(t);
            float l=.68f+.28f*normal.y-.21f*normal.x+.22f*normal.z;
            return point(p+normal*radius,color(rgb,l,glint*std::max(0.f,l-.9f)*245));
        };
        for(int i=0;i<n;i++){
            float x=tau*i/n,y=tau*(i+1)/n;
            quad(end(a,r,x),end(a,r,y),end(b,r2,y),end(b,r2,x));
        }
    }
    void hand(const Instrument& d,V impact,float t){
        // A palm with four independently flexing fingers and an opposed thumb.
        float side=d.left?-1:1,swipe=d.art==14?.25f*sinf(t*32):0;
        float length=d.art==9?.38f:d.art==5?.29f:.14f;
        float lift=t<.029f?.57f*(1-t/.029f):std::min(1.f,std::max(0.f,(t-length*.47f)*6));
        float bend=d.cup*.14f+lift*.16f;
        V dir{-.33f*side,.06f+d.tilt*.35f,.94f},across{.94f,0,.33f*side};
        V tip=impact+V{swipe,.066f+lift*.61f,0},knuckle=tip+dir*.49f+V{0,bend,0};
        float width=.185f+.10f*d.span;
        unsigned skin=0xc98258;
        V palm=knuckle+dir*.39f;
        tube(knuckle,palm,width,width*.89f,skin,12,.09f);
        tube(palm,palm+dir*.19f,width*.89f,.14f,skin,12,.07f);
        tube(palm+dir*.19f,palm+dir*.43f,.144f,.171f,0x47352e,12,.2f);
        for(int j=0;j<4;j++){
            float x=(j-1.5f)*width*.47f,reach=j==0?.085f:j==3?.062f:0;
            V a=knuckle+across*x,b=tip+across*(1.12f*x)+dir*reach;
            V mid=(a+b)*.5f+V{0,.031f+d.cup*.06f,0};
            tube(a,mid,.068f,.057f,skin,8,.08f);tube(mid,b,.057f,.047f,skin,8,.08f);
            tube(b,b-dir*.05f,.047f,.012f,0xd79469,8,.05f);
        }
        V thumb=palm-across*(width*.79f*side);
        V kn=thumb-dir*.22f-across*(.14f*side);
        tube(thumb,kn,.089f,.08f,skin,8,.08f);tube(kn,kn-dir*.21f,.08f,.045f,skin,8,.08f);
    }
    void drum(const Pose& view,int index){
        auto& d=view.drums[index];
        float r=d.r,h=d.h;
        int n=view.count>4&&!view.focus?32:48;
        bool chosen=index==view.selected;
        unsigned chrome=0xb9c1ca,brass=0xd7a565;
        unsigned body=view.mode==2?0x276779:d.rgb;
        float t=d.time*(view.mode==3?.34f:1);
        float age=std::max(0.f,t-.029f);
        float damping=5.8f/std::max(.21f,d.decay)+d.pressure*18;
        if(d.art==3||d.art==5||d.art==12)damping+=14;
        float strike=t<.029f||d.art==9?0:d.force*expf(-age*damping);
        float travel=age*std::clamp(4.6f*sqrtf(d.hz/250),2.5f,8.f);
        tag=index*12+8;
        // Turned staves, broad shoulder, curved belly and open tapered foot.
        float foot=r*(d.wood==4?.91f:.685f);
        auto radius=[&](float u){
            float bottom=foot+(r-foot)*u;
            return bottom+r*(d.belly-.87f)*sinf(u*3.14159265f)*(.32f+1.11f*u);
        };
        int sections=d.wood==4?4:16;
        for(int i=0;i<n;i++){
            float a=tau*i/n,b=tau*(i+1)/n;
            float grain=(d.wood==2?.012f:.046f)*sinf((i/2)*72.4f);
            auto node=[&](int j,float angle){
                float u=float(j)/sections;
                float lightness=light(angle)*(.69f+.42f*u)+grain+.025f*sinf(i*16+j*.97f);
                float seam=(i%2==0&&angle==a)?.86f:1;
                float flash=shine(angle)*(d.wood==2?112:60)*sinf(u*3.14159265f);
                return point(polar(radius(u),angle,(u-1)*h),color(body,lightness*seam,flash));
            };
            for(int j=0;j<sections;j++)quad(node(j,a),node(j,b),node(j+1,b),node(j+1,a));
        }
        band(-h,-h+.10f,foot+.025f,foot+.035f,0x20252a,.15f,n);
        band(-h+.10f,-h+.13f,foot+.035f,foot+.03f,chrome,.8f,n);
        if(h>2){
            for(float u:{.24f,.78f})band((u-1)*h,(u-1)*h+.042f,radius(u)+.018f,radius(u)+.024f,d.wood==1?brass:0x754529,.35,n);
        }
        band(-.20f,-.10f,r*1.058f,r*1.075f,chrome,1,n);
        band(-.10f,-.04f,r*1.075f,r*1.035f,chrome,1.35f,n);
        band(-.04f,-.016f,r*1.035f,r*.985f,chosen?0xeab05b:0xada59a,.54f,n);
        for(int j=0;j<6;j++){
            float theta=tau*(j+.5f)/6,k=std::min(.255f,1.1f/h);
            V a=polar(r*1.088f,theta,-.115f),b=polar(radius(1-k)+.088f,theta,-h*k);
            tube(a,b,.029f,.04f,chrome);
            tube(polar(r,theta,-.128f),a,.082f,.075f,chrome);
            tube(b,b+V{0,.185f,0},.068f,.081f,chrome,6);
            tube(b,b+V{0,-.129f,0},.064f,.06f,brass,6);
            tube(b,polar(radius(1-k)-.086f,theta,-h*k),.082f,.134f,0x828994);
        }
        // Thin tensioned head, hit-dependent travel and damped radial motion.
        float dx=d.pos*(d.left?-.45f:.45f),dz=d.pos*.89f;
        int rings=strike>.004f?16:7;
        auto head=[&](int j,int i){
            float u=float(j)/rings,angle=tau*i/n;
            float x=u*cosf(angle),z=u*sinf(angle),dist=std::hypot(x-dx,z-dz);
            float wave=std::sin(19*dist-travel*16)*expf(-5*fabsf(dist-travel));
            float ripple=view.vibrate?strike*(1-u*u)*(.23f*wave+.05f*sinf(33*t)*cosf(5*u)):0;
            float texture=.03f*sinf(31*x+55*z)+.022f*sinf(51*x-39*z);
            float shade=1.f-u*u*.17f-.06f*x+texture;
            float glow=strike*std::max(0.f,1-7*dist);
            unsigned base=d.skin==2?0xece7d9:d.skin==1?0xc79260:0xf2ce96;
            if(view.mode==2){base=0x4ecac8;shade=.46f+.3f*std::cos(7*u)+.33f*glow;}
            if(view.mode==1&&dist<.18f&&chosen)base=0xf78c36;
            return point({x*r,.009f+ripple,z*r},color(base,shade,95*glow+wave*strike*68));
        };
        std::array<Vertex,49> prev{},row{};
        for(int j=0;j<=rings;j++){
            tag=index*12+(j<=rings*.38?4:j>=rings*.91?8:0);
            for(int i=0;i<=n;i++){
                row[i]=head(j,i);
                if(j&&i)quad(prev[i-1],prev[i],row[i],row[i-1]);
            }
            prev=row;
        }
        tag=index*12;
        V impact{r*dx,.036f,r*dz};
        if(strike>.025f||chosen){
            float rad=(.12f+.07f*d.span+.47f*strike)*r;
            impact.y+=.082f*strike;
            for(int j=0;j<24;j++){
                auto dot=[&](int k,float radius){return point(impact+polar(radius,tau*k/24,0),
                    color(strike>.025f?0xfff4ba:0x7d4725,1));};
                quad(dot(j,rad),dot(j+1,rad),dot(j+1,rad+.042f),dot(j,rad+.042f));
            }
        }
        if(view.mics){
            tag=100+index;
            float tilt=d.axis*.0174533f;
            V mount{.46f*r,-.165f,-.96f*r};
            V capsule{.36f*r,.16f+.011f*d.dist,-.53f*r};
            V back=capsule+V{0,.32f*cosf(tilt),-.42f*sinf(tilt)};
            tube(mount,back,.026f,.026f,chrome);
            tube(mount,mount+V{0,.12f,.105f},.073f,.073f,0x202329);
            tube(back,capsule,.077f,.098f,0x272e35,10,.27f);
            tube(capsule,capsule+(capsule-back)*.35f,.104f,.072f,d.mic==1?brass:0x737987,10,.52f);
            tube(capsule+(capsule-back)*.35f,capsule+(capsule-back)*.40f,.072f,.005f,0x202222);
        }
        if(view.hands&&t<.26f&&d.force>0){tag=index*12;hand(d,impact,t);}
    }
    void build(const Pose& p){
        triangles.clear();ids.clear();
        ca=cosf(p.yaw);sa=sinf(p.yaw);cp=cosf(p.pitch);sp=sinf(p.pitch);
        int n=p.focus?1:p.count;
        fit=std::min(1.f,3.75f/n);
        float width=0,h=0;
        for(int i=0;i<n;i++){
            auto d=p.drums[p.focus?p.selected:i];
            width+=d.r*std::max(1.15f,d.belly)*2+.13f;
            h=std::max(h,d.h);
        }
        scale=p.zoom*std::min(556.f/width,348.f/(2.03f+.9f*h));
        float at=-width*.5f;
        for(int i=0;i<n;i++){
            int index=p.focus?p.selected:i;
            auto& d=p.drums[index];
            float half=d.r*std::max(1.15f,d.belly)+.065f;
            float across=at+half;
            offset={across,h*.48f-.20f,-std::abs(across)*.17f};
            drum(p,index);at+=2*half;
        }
    }
};
// One offscreen context per loaded plugin library. All calls run on the UI side.
class Renderer {
    std::mutex guard;
    int clients=0;
    bool initialized=false,ready=false;
public:
    // Each editor owns its targets. Differently sized windows can share
    // the renderer without reallocating textures on every frame.
    struct Surface {
        bgfx::FrameBufferHandle target=BGFX_INVALID_HANDLE;
        bgfx::TextureHandle staging=BGFX_INVALID_HANDLE;
        int w=0,h=0;
        void release(){
            if(bgfx::isValid(target))bgfx::destroy(target);
            if(bgfx::isValid(staging))bgfx::destroy(staging);
            *this=Surface{};
        }
        bool resize(int width,int height){
            if(w==width&&h==height)return true;
            release();
            auto limit=bgfx::getCaps()->limits.maxTextureSize;
            if(width<1||height<1||unsigned(width)>limit||unsigned(height)>limit)return false;
            using F=bgfx::TextureFormat;
            bgfx::TextureHandle attachments[]={
                bgfx::createTexture2D(width,height,false,1,F::BGRA8,BGFX_TEXTURE_RT),
                bgfx::createTexture2D(width,height,false,1,F::D24S8,BGFX_TEXTURE_RT)};
            if(bgfx::isValid(attachments[0])&&bgfx::isValid(attachments[1]))
                target=bgfx::createFrameBuffer(2,attachments,true);
            if(!bgfx::isValid(target)){
                for(auto handle:attachments)if(bgfx::isValid(handle))bgfx::destroy(handle);
                return false;
            }
            staging=bgfx::createTexture2D(width,height,false,1,F::BGRA8,BGFX_TEXTURE_BLIT_DST|BGFX_TEXTURE_READ_BACK);
            if(!bgfx::isValid(staging)){release();return false;}
            w=width;h=height;return true;
        }
    };
private:
    Surface fallback;
    bgfx::ProgramHandle program=BGFX_INVALID_HANDLE;
    bgfx::VertexLayout layout;
    Mesh mesh;
public:
    const char* backend="Unavailable";
    void open(){
        std::lock_guard<std::mutex> lock(guard);
        if(clients++)return;
        bgfx::Init init;
        init.type=bgfx::RendererType::Vulkan;
        init.swapChain.width=init.swapChain.height=0;
        init.limits.maxEncoders=1;
        init.limits.minTransientVbSize=4096*1024;
        init.limits.minTransientIbSize=16384;
        init.limits.numDrawCalls=64;
        if(!bgfx::init(init))return;
        initialized=true;
        auto api=bgfx::getRendererType();
        bool vk=api==bgfx::RendererType::Vulkan;
        if(!vk && api!=bgfx::RendererType::OpenGL)return;
        layout.begin().add(bgfx::Attrib::Position,3,bgfx::AttribType::Float)
            .add(bgfx::Attrib::Color0,4,bgfx::AttribType::Uint8,true).end();
        auto shader=[](const auto& bytes){return bgfx::createShader(bgfx::copy(bytes,sizeof(bytes)));};
        program=bgfx::createProgram(vk?shader(spirv_vs):shader(glsl_vs),
                                     vk?shader(spirv_fs):shader(glsl_fs),true);
        ready=bgfx::isValid(program);
        if(ready)backend=bgfx::getRendererName(api);
    }
    void close(Surface* surface=nullptr){
        std::lock_guard<std::mutex> lock(guard);
        if(surface)surface->release();
        if(--clients || !initialized)return;
        if(bgfx::isValid(program))bgfx::destroy(program);
        fallback.release();
        program=BGFX_INVALID_HANDLE;
        bgfx::shutdown();
        initialized=ready=false;backend="Unavailable";
    }
    bool draw(Pose pose,uint32_t* pixels,int width=W,int height=H,Surface* surface=nullptr){
        std::lock_guard<std::mutex> lock(guard);
        if(!ready)return false;
        Surface& frame=surface?*surface:fallback;
        if(!frame.resize(width,height))return false;
        auto target=frame.target;
        auto staging=frame.staging;
        mesh.build(pose);
        auto count=uint32_t(mesh.triangles.size());
        if(bgfx::getAvailTransientVertexBuffer(count,layout)<count)return false;
        bgfx::TransientVertexBuffer buffer;
        bgfx::allocTransientVertexBuffer(&buffer,count,layout);
        auto dst=reinterpret_cast<Vertex*>(buffer.data);
        for(auto v:mesh.triangles){
            v.x*=2.f/W; v.y*=2.f/H;
            *dst++=v;
        }
        bgfx::setViewFrameBuffer(0,target);
        bgfx::setViewRect(0,0,0,width,height);
        bgfx::setViewClear(0,BGFX_CLEAR_COLOR|BGFX_CLEAR_DEPTH,0u,1.f);
        bgfx::setVertexBuffer(0,&buffer);
        bgfx::setState(BGFX_STATE_WRITE_RGB|BGFX_STATE_WRITE_A|BGFX_STATE_WRITE_Z|BGFX_STATE_DEPTH_TEST_LESS);
        bgfx::submit(0,program);
        bgfx::blit(1,{.handle=staging},{.handle=bgfx::getTexture(target)});
        bgfx::frame();
        auto done=bgfx::read({.handle=staging},pixels);
        while(int32_t(bgfx::frame()-done)<0){}
        if(bgfx::getCaps()->originBottomLeft)
            for(int y=0;y<height/2;y++)std::swap_ranges(pixels+y*width,pixels+(y+1)*width,pixels+(height-1-y)*width);
        return true;
    }
};
}
