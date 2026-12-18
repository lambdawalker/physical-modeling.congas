// SPDX-License-Identifier: MIT
#include "Engine.hpp"
#include "vendor/pulso/common/include/pm/midi/order.hpp"
#include <cassert>
#include <chrono>
#include <memory>
#include <numeric>

struct Event {unsigned frame; unsigned char data[3]; unsigned size=3;};
using Sequence=std::vector<Event>;
using Samples=std::vector<float>;
static Samples render(Engine& e,Sequence events,int frames=20000,int block=256,double rate=48000,
                      double tempo=0,bool playing=true){
    Samples out(frames*2);
    unsigned k=0;
    for(int f=0;f<frames;f+=block){
        unsigned next=k,n=std::min(block,frames-f);
        while(next<events.size()&&events[next].frame<f+n)events[next++].frame-=f;
        float* stereo[]={out.data()+f,out.data()+frames+f};
        e.run(nullptr,stereo,n,next==k?nullptr:&events[k],next-k,rate,tempo,f*tempo/(60*rate),playing);
        k=next;
    }
    for(float x:out)assert(std::isfinite(x)&&std::abs(x)<=1);
    return out;
}
static double power(const Samples& s){
    return std::inner_product(s.begin(),s.end(),s.begin(),0.);
}
static void parameters(){
    auto pass=[](int id,float v){
        auto e=std::make_unique<Engine>();
        e->setParameterValue(Pressure,42);
        e->setParameterValue(id,v);
        return render(*e,{{0,{144,36,103}},{4000,{144,48,107}},{5500,{144,39,99}},
                          {9500,{144,46,111}},{15000,{144,40,96}}},24000);
    };
    for(int i=0;i<=Seed;i++){
        if(i>Art&&i<slotsId)continue;
        if(i>=Bpm&&i<=Humanize)continue;
        auto k=spec(i);
        auto x=pass(i,k.low),y=pass(i,k.high);
        for(size_t j=0;j<x.size();j++)x[j]-=y[j];
        if(power(x)<1.e-7){std::fprintf(stderr,"Inactive parameter %s\n",k.name);std::abort();}
    }
    auto phrase=[](int id,float v){
        auto e=std::make_unique<Engine>();e->setParameterValue(ClockMode,1);e->setParameterValue(id,v);
        return render(*e,{},180000);
    };
    for(int id:{Bpm,ClockMode,Preset,Swing,Humanize,custom}){
        auto k=spec(id);assert(phrase(id,k.low)!=phrase(id,id==ClockMode?1:k.high));
    }
}
static void articulation(){
    for(int d=0;d<drumCount;d++){
        auto e=std::make_unique<Engine>();e->setParameterValue(Profile,d);
        e->setParameterValue(Coupling,0);e->setParameterValue(Room,0);
        for(int art=0;art<strokes;art++){
            e->activate();e->setParameterValue(Art,art);
            double rms=power(render(*e,{{0,{144,36,105}}},8000));
            assert(art==Choke?rms==0:rms>.0001);
        }
        e->setParameterValue(Art,Open);
        e->activate();auto soft=render(*e,{{0,{144,36,25}}});
        e->activate();auto loud=render(*e,{{0,{144,36,115}}});
        assert(power(soft)<.35*power(loud));
        e->activate();auto choked=render(*e,{{0,{144,47,120}},{122,{144,45,90}}});
        for(int i=2000;i<20000;i++)assert(choked[i]==0&&choked[i+20000]==0);
    }
}
static void controllers(){
    auto e=std::make_unique<Engine>();
    e->setParameterValue(slotsId,7);
    for(int d=0;d<7;d++){
        for(auto m:factory)assert(mapped(e->a,d,m.cc)==baseFor(d)+m.field);
        for(int j=0;j<12;j++){
            render(*e,{{0,{144,(unsigned char)(36+12*d+j),100}}},1);
            assert(e->voices[d].lastArt==j);
        }
        e->setParameterValue(baseFor(d)+Art,Rim);
        render(*e,{{0,{(unsigned char)(144+d),27,84}}},1);
        assert(e->voices[d].lastArt==Open);
        for(int j=0;j<3;j++){
            render(*e,{{0,{(unsigned char)(144+d),(unsigned char)(24+j),84}}},1);
            assert(e->voices[d].lastArt==MutedSlap+j);
        }
    }
    e->setParameterValue(mapStart,(Snap+1)*128+20);
    assert(mapped(e->a,1,20)==Snap&&mapped(e->a,0,29)<0);
    e->setParameterValue(FactoryCC,0);assert(mapped(e->a,0,20)==Snap&&mapped(e->a,0,1)<0);
    e->setParameterValue(FactoryCC,1);
    pm::midi::EventOrder<Event> queue;
    Event msgs[]={{40,{144,36,100}},{0,{176,26,0}},{40,{176,26,127}}};
    auto order=queue.prepare(msgs,3);
    render(*e,{order,order+3},128);
    assert(e->voices->lastArt==Rub);
    e->activate();
    render(*e,{{0,{176,1,127}},{0,{144,36,100}},{480,{176,1,0}}},481);
    assert(e->voices->grip>.9);
    render(*e,{},300);assert(e->voices->grip<.001);
    e->setParameterValue(Coupling,0);e->activate();
    float storage[16][256]{};float* bus[16];
    for(int i=0;i<16;i++)bus[i]=storage[i];
    Event event{0,{144,108,116}};
    e->run(nullptr,bus,256,&event,1,48000,0,0,true,true);
    for(int i=0;i<16;i++)assert((power(Samples(bus[i],bus[i]+256))>0)==(i==12||i==13));
    e->run(nullptr,bus,256,&event,0,48000,0,0,true,true);
    for(int i=0;i<8;i++)e->run(nullptr,bus,256,&event,0,48000,0,0,true,true);
    assert(power(Samples(bus[14],bus[14]+256))>0);
}
static void timing(){
    auto e=std::make_unique<Engine>();
    e->setParameterValue(Humanize,12);e->setParameterValue(Swing,36);
    for(unsigned char p=30;p<=35;p++){
        Sequence hits={{51,{144,p,102}}};
        e->activate();auto a=render(*e,hits,256000,113);
        e->activate();auto b=render(*e,hits,256000,512);
        assert(a==b&&power(a)>4&&e->a[phraseMeter]==0);
    }
    e->setParameterValue(ClockMode,2);e->activate();
    assert(power(render(*e,{},44100,96,44100,120,false))==0);
    assert(power(render(*e,{},44100,96,44100,120,true))>0);
    e->setParameterValue(slotsId,7);
    Sequence hits;
    for(int j=0;j<7;j++){
        int b=baseFor(j);
        e->setParameterValue(b+Profile,17);
        for(int i:{Tune,Rigidity,Decay,Volume})e->setParameterValue(b+i,spec(i).high);
        for(int i:{Diameter,Mass})e->setParameterValue(b+i,spec(i).low);
    }
    for(int j=0;j<450;j++)hits.push_back({unsigned(j*90),{144,(unsigned char)(36+j%84),127}});
    for(int rate:{22050,44100,48000,96000,192000})render(*e,hits,48000,127,rate);
}
int main(){
    articulation();controllers();timing();parameters();
    std::puts("DSP, profiles, control endpoints, transport, MIDI, 16 outputs and sample rates passed");
}
