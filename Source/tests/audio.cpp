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
static void surface(){
    auto play=[](Sequence events,int block=128){
        auto e=std::make_unique<Engine>();
        return render(*e,events,6000,block);
    };
    Sequence a={{0,{185,102,29}},{0,{185,103,81}},{0,{153,36,105}}};
    auto target=play(a);
    assert(power(target)>0&&target==play(a,19));
    auto engine=std::make_unique<Engine>();
    engine->auditions.push({{{strikeHand::head,29,81}},0,Open,105});
    assert(target==render(*engine,{},6000));
    assert(engine->getParameterValue(pointMeter)==1+29+81*128);
    // A later aim never moves the strike already propagating in the head.
    auto b=a;b.push_back({344,{185,102,99}});assert(target==play(b));
    for(unsigned char cc:{102,103,104,108,109}){
        b=a;b.insert(b.end()-1,{0,{185,cc,111}});
        assert(target!=play(b));
    }
    auto classic=play({{0,{144,36,105}}});
    b=a;b.back().data[0]=144;assert(classic==play(b));
    for(unsigned char reset:{20,121}){
        b=a;b.insert(b.end()-1,{0,{185,reset,0}});
        assert(classic==play(b));
    }
    // The secondary contact must also return to the classic angle after CC20.
    auto radial=play({{0,{176,20,60}},{0,{144,36,105}}});
    assert(radial==play({{0,{176,102,42}},{0,{176,108,90}},{0,{176,20,60}},{0,{144,36,105}}}));
    for(unsigned char area:{64,127}){
        Sequence wall={{0,{176,104,area}},{0,{144,36,105}}};
        auto sound=play(wall);
        wall.insert(wall.begin(),{0,{176,108,90}});
        assert(sound==play(wall));
    }
    // Move the resting hand during the ring. Prior samples must not change.
    b=a;b.push_back({200,{176,1,110}});
    auto fixed=play(b);
    b.push_back({600,{176,106,80}});b.push_back({600,{176,107,86}});
    auto moved=play(b);
    assert(std::equal(moved.begin(),moved.begin()+600,fixed.begin())&&fixed!=moved);
    b.back().data[2]=41;assert(moved!=play(b));
    for(unsigned char area:{0,64,127}){
        auto at=[&](unsigned char x,unsigned char y){
            return play({{0,{176,104,area}},{0,{176,102,x}},{0,{176,103,y}},{0,{144,36,100}}});
        };
        auto middle=at(64,64);
        assert(power(middle)>0&&middle!=at(111,64)&&middle!=at(64,111));
    }
    auto mappedHit=std::make_unique<Engine>();
    mappedHit->setParameterValue(mapStart,(Snap+1)*128+102);
    render(*mappedHit,{{0,{176,102,99}},{0,{144,36,100}}},1024);
    assert(!mappedHit->getParameterValue(pointMeter));
}
static void handGestures(){
    auto play=[](Sequence events){
        auto e=std::make_unique<Engine>();
        return render(*e,events,5000);
    };
    int radius=-1;
    std::vector<Samples> sounds;
    for(int g=0;g<Gestures::count;g++){
        auto cc=static_cast<unsigned char>((128*g+64)/Gestures::count);
        auto key=static_cast<unsigned char>(gestures::flat+g);
        auto e=std::make_unique<Engine>();
        auto x=render(*e,{{0,{176,110,cc}},{0,{144,36,105}}},5000);
        assert(selectedAction(e->a,0)==key&&x==play({{0,{144,key,105}}}));
        assert((power(x)>0)==(key!=gestures::press));
        for(auto& y:sounds)assert(y!=x);
        sounds.push_back(x);
        auto at=std::make_unique<Engine>();
        auto xy=render(*at,{{0,{176,102,29}},{0,{176,103,81}},{0,{176,110,cc}},{0,{144,36,105}}},5000);
        auto ui=std::make_unique<Engine>();
        ui->auditions.push({{{strikeHand::head,29,81}},0,key,105});
        assert(xy==render(*ui,{},5000));
        assert(gestures::actionOf(at->voices[0].code)==key);
        auto fixed=std::make_unique<Engine>();
        fixed->setParameterValue(Pressure,46);fixed->setParameterValue(VPressure,0);
        fixed->setParameterValue(Release,155);fixed->setParameterValue(ReleaseVar,0);
        render(*fixed,{{0,{176,20,37}},{0,{176,110,cc}},{0,{144,36,105}}},1);
        const auto& v=fixed->voices[0];
        if(!g)radius=(v.code>>11)&255;
        assert(int((v.code>>11)&255)==radius&&v.held==0);
        assert(std::abs(v.from-.46)<1e-6&&std::abs(v.length-.155)<1e-6);
        assert(fixed->a[Position]==ccValue(Position,37)&&fixed->a[Release]==155);
        assert(!fixed->a[Gestures::id(1)]);
    }
    // Changing the selection cannot affect a ringing note. Press is a
    // separate event that re-engages the configured pressure envelope.
    Sequence seq={{0,{176,1,90}},{0,{176,22,1}},{0,{176,23,0}},{0,{144,16,107}}};
    auto ring=play(seq);
    seq.push_back({1100,{176,110,127}});assert(ring==play(seq));
    seq.push_back({1200,{144,21,100}});auto damped=play(seq);
    assert(ring!=damped&&std::equal(ring.begin(),ring.begin()+1200,damped.begin()));
    assert(play({{0,{176,110,127}},{0,{176,26,0}},{0,{144,36,90}}})==play({{0,{144,27,90}}}));
    assert(play({{0,{176,110,127}},{0,{144,37,90}}})==play({{0,{144,37,90}}}));
}
static void strikeVariation(){
    const Sequence notes={{0,{144,36,94}},{4021,{144,36,94}},{8099,{144,36,94}}};
    auto perform=[&](float depth,int block){
        auto e=std::make_unique<Engine>();
        e->setParameterValue(aimId(0,0),40);
        e->setParameterValue(aimId(0,2),1);
        e->setParameterValue(Depths::id(StrikeX,0),depth);
        e->setParameterValue(Depths::id(Strength,0),depth);
        auto samples=render(*e,notes,16000,block);
        assert(e->getParameterValue(aimId(0,0))==40);
        assert(e->getParameterValue(Depths::id(StrikeX,1))==0);
        return samples;
    };
    auto varied=perform(35,64);
    assert(varied==perform(35,511)&&varied!=perform(0,64));
}
static void executionNotes(){
    auto e=std::make_unique<Engine>();
    auto b=e->book();
    pm::play::Route r{1,0};
    auto put=[&](int i,int v){e->setParameterValue(b.base+i,float(v));};
    put(b.keyId(126),r.code());
    put(b.start(r)+pm::play::SpreadX,1);put(b.start(r)+pm::play::SpreadY,1);
    put(b.start(r)+pm::play::Pressure,74);
    auto check=[&](int mode,int plus,int second,int target){
        put(pm::play::Book::modeId,mode);
        Sequence seq={{0,{178,102,(unsigned char)plus}},{0,{178,112,(unsigned char)second}},
                      {1,{146,126,100}}};
        assert(power(render(*e,seq,256))>0);
        assert(int(e->getParameterValue(pointMeter+1))==1+target+16*128);
        assert(e->getParameterValue(pointMeter)==0);
        assert(e->getParameterValue(stride+Pressure)!=73);
    };
    check(0,10,127,54);check(1,76,0,76);check(2,10,15,59);
    put(b.keyId(126),1);e->activate();
    assert(power(render(*e,{{0,{146,126,100}}},256))==0);
}
int main(){
    executionNotes();
    strikeVariation();
    handGestures();
    surface();
    articulation();controllers();timing();parameters();
    std::puts("DSP, profiles, control endpoints, transport, MIDI, 16 outputs and sample rates passed");
}
