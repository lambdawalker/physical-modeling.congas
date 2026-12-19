// SPDX-License-Identifier: MIT
#pragma once
#include "vendor/pulso/common/include/pm/play/execution.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "vendor/pulso/common/include/pm/dsp/performance.hpp"
#include "vendor/pulso/common/include/pm/engines/strike/gestures.hpp"

enum ShellMaterial {Oak,Ash,Glass,Hardwood,Frame};
enum Skin {Hide,Thick,Fibre};
struct Drum {
    const char *name,*role;
    float diameter,height,open,decay,belly;
    ShellMaterial shell;
    Skin skin;
    unsigned color;
};
// Profile order is saved in the host. See docs/Model.md for the measured
// comparison, published sizes and the assumptions behind the playing defaults.
constexpr Drum drums[]={
    {"Classic Conga","Segundo",11.75,30,249,.61,1.18,Oak,Hide,0xc96525},
    {"Classic Tumba","Salidor",12.5,30,195,.68,1.17,Oak,Hide,0x9e3825},
    {"Classic Quinto","Lead",11,30,305,.49,1.20,Oak,Hide,0xe5963c},
    {"Galaxy Requinto","High lead",9.75,30,348,.42,1.27,Glass,Hide,0x187987},
    {"Palladium Super","Super tumba",14,30,147,.83,1.13,Ash,Thick,0xc48547},
    {"Floatune Tumba","Low tumba",13,30,175,.77,1.16,Hardwood,Hide,0x92452c},
    {"Compact 11","Travel quinto",11,3,294,.36,1.02,Frame,Fibre,0x375769},
    {"Ash Requinto","Requinto",9.75,30,370,.40,1.21,Ash,Hide,0xd49a53},
    {"Ash Quinto","Quinto",11,30,294,.56,1.17,Ash,Hide,0xe5ac54},
    {"Ash Conga","Conga",11.75,30,233,.69,1.16,Ash,Hide,0xd78b46},
    {"Ash Tumba","Tumba",12.5,30,185,.80,1.15,Ash,Thick,0xb57445},
    {"Bahia 10","Super quinto",10,28,330,.39,1.19,Hardwood,Hide,0xa72b29},
    {"Solar Quinto","Fiberglass",11,30,311,.62,1.26,Glass,Fibre,0x278d89},
    {"Solar Conga","Fiberglass",11.75,30,262,.76,1.24,Glass,Fibre,0x29678e},
    {"Solar Tumba","Fiberglass",12.5,30,208,.88,1.23,Glass,Fibre,0x584077},
    {"Matanzas 12","Tres dos",12,29,220,.52,1.14,Hardwood,Thick,0x894226},
    {"Havana 13.5","Super tumba",13.5,31,156,.79,1.14,Oak,Thick,0x774538},
    {"Pocket 8","Mini",8,16,415,.31,1.16,Oak,Hide,0xcd7e24},
    {"Studio Low","Tumba",12.5,30,219,.77,1.18,Oak,Hide,0x91392a},
    {"Studio Mid","Conga",11.75,30,264,.57,1.17,Oak,Hide,0xc37827},
    {"Studio High","Quinto",11,30,388,.54,1.14,Ash,Hide,0x316a62},
    {"Stand Quinto","Quinto",11,30,173,.95,1.20,Hardwood,Hide,0xcc7939},
    {"Stand Conga","Conga",11.75,30,158,1.24,1.18,Hardwood,Hide,0xba5129},
    {"Stand Tumba","Tumba",12.5,30,148,1.10,1.17,Hardwood,Hide,0x993333},
    {"Performer 12.5","Tumba",12.5,30,185,.76,1.16,Oak,Hide,0x8a3034},
    {"Patio Quinto","Quinto",11,30,231,.50,1.17,Oak,Hide,0x21948b},
    {"Stage Conga","Conga",11.75,30,275,.62,1.16,Ash,Hide,0xa85a29}
};
constexpr int drumCount=sizeof drums/sizeof *drums;
constexpr auto menu=[]{
    std::array<int,drumCount> result{};
    auto before=[](const char* a,const char* b){
        while(*a&&*a==*b){++a;++b;}return *a<*b;
    };
    for(int i=0;i<drumCount;i++){
        int k=i;
        while(k&&before(drums[i].name,drums[result[k-1]].name)){result[k]=result[k-1];--k;}
        result[k]=i;
    }
    return result;
}();
inline int stepProfile(int id,int step){
    int j=int(std::find(menu.begin(),menu.end(),id)-menu.begin());
    return menu[(j+drumCount+step)%drumCount];
}
enum Stroke {Open,Heel,Tip,Slap,Bass,Muffled,OpenSlap,Touch,Rim,Choke,Press,Flam,MutedSlap,ShellTap,Rub,strokes};
constexpr const char* strokeNames[]={"Open tone","Heel","Toe / tip","Closed slap","Bass","Muted tone","Open slap","Touch","Rim","Choke","Press bend","Flam","Muted slap","Shell tap","Finger rub"};
constexpr const char* shortNames[]={"O","H","T","S","B","M","OS","t","R","X","P","F","MS","K","G"};
constexpr const char* grooves[]={"Marcha","Son 2-3","Son 3-2","Bolero","Cha-cha","Guaguanco"};
constexpr const char* shells[]={"Profile","Siam oak","Ash","Fiberglass","Hardwood","Compact"};
constexpr const char* skins[]={"Profile","Rawhide","Thick hide","Synthetic"};
constexpr const char* hands[]={"Alternate","Left","Right"};
constexpr const char* micTypes[]={"Dynamic","Condenser","Ribbon"};
constexpr const char* states[]={"Off","On"};
constexpr const char* clocks[]={"Stopped","Internal","Host"};
constexpr const char* rooms[]={"Booth","Studio","Hall"};
constexpr int maxSlots=7,keysPerDrum=12,phraseBase=84,firstNote=36,phraseNote=30;
enum Field {
    Profile,Tune,Decay,Firm,Position,Pressure,Angle,Volume,
    VTune,VDecay,VFirm,VPosition,VPressure,VAngle,VVolume,
    Diameter,Height,Belly,Wood,Head,Mass,Rigidity,Port,Split,
    Hand,Span,Cup,Snap,Rebound,Slide,SlapDelay,Contact,Release,Delay,FinalGrip,Curve,ReleaseVar,
    Mic,Distance,Axis,Pan,Send,Bleed,Muted,Solo,Art,
    Hit,Energy,stride
};
constexpr int baseFor(int d){return stride*d;}
enum Global {
    slotsId=stride*maxSlots,Master,Room,RoomSize,Coupling,Temperature,Width,
    Bpm,ClockMode,Preset,Swing,Humanize,Accent,Drift,Fatigue,VelocityCurve,Seed,FactoryCC,
    custom,globalEnd,gridStart=globalEnd,mapStart=gridStart+32*maxSlots,ccMeter=mapStart+16,
    phraseMeter,stepMeter,Peak,pointMeter,restMeter=pointMeter+maxSlots,handMeter=restMeter+maxSlots,gestureStart=handMeter+maxSlots
};
namespace gestures = pm::engines::strike::gesture;
using Gestures = gestures::Bank<gestureStart,maxSlots>;
// Append per-drum performance parameters after v2 kit and host IDs.
enum AimField { StrikeX=stride, StrikeY, Strength, TurnAngle, FingerSpread };
constexpr int aimId(int d,int axis){return Gestures::total+3*d+axis;}
using Depths=pm::dsp::DepthBank<Gestures::total+3*maxSlots,maxSlots,
    Span,Cup,Snap,Rebound,Slide,SlapDelay,Contact,Delay,FinalGrip,
    StrikeX,StrikeY,Strength,TurnAngle,FingerSpread>;
constexpr int shapeId(int d){return Depths::route+d;}
using Executions=pm::play::Library<pm::play::Cuero,Depths::route+maxSlots>;
constexpr int total=Executions::end;
constexpr const char* areaShapes[]={"Ellipse","Rectangle"};
static_assert(Executions::first*128+127<=131071);
inline int variationId(int d,int field){
    if(field>=Tune&&field<=Volume)return baseFor(d)+VTune+field-Tune;
    if(field==Release)return baseFor(d)+ReleaseVar;
    return Depths::id(field,d);
}
inline int selectedAction(const float* a,int d){
    return Gestures::selected(a,d,int(a[baseFor(d)+Art]));
}
inline const char* actionName(int /*drum*/,int action){
    if(Gestures::direct(action))return gestures::names[action-gestures::flat+1];
    if(action<0||action>=strokes)return "?";
    return strokeNames[action];
}
inline const char* actionSymbol(int /*drum*/,int action){
    if(Gestures::direct(action))return gestures::symbols[action-gestures::flat];
    if(action<0||action>=strokes)return "?";
    return shortNames[action];
}
inline int actionKey(int d,int action){
    if(Gestures::direct(action))return action;
    if(action==Open)return 27;
    return action<12?firstNote+12*d+action:24+action-12;
}
inline int nextAction(int d,int action,bool reverse){
    int count=strokes+(Gestures::drum(d)?Gestures::count:0);
    int index=Gestures::direct(action)?strokes+action-gestures::flat:action;
    index=(index+(reverse?count-1:1))%count;
    return index<strokes?index:gestures::flat+index-strokes;
}
struct Control {
    const char *name,*symbol,*unit;
    float low,high,start;
    const char* const* choices=nullptr;
    bool integer=false;
};
constexpr const char* curves[]={"Linear","Fast","S-curve"};
constexpr Control fields[]={
    {"Profile","profile","",0,drumCount-1,0,nullptr,true},
    {"Tuning","tune","st",-12,12,0},{"Decay","decay","%",20,200,100},
    {"Finger firmness","firm","%",0,100,57},{"Strike radius","radius","%",0,100,50},
    {"Hand pressure","pressure","%",0,100,0},{"Hand angle","angle","deg",0,75,22},
    {"Level","level","dB",-48,6,-4},
    {"Tuning variation","tune_var","%",0,100,7},{"Decay variation","decay_var","%",0,100,9},
    {"Firmness variation","firm_var","%",0,100,18},{"Radius variation","radius_var","%",0,100,20},
    {"Pressure variation","pressure_var","%",0,100,4},{"Angle variation","angle_var","%",0,100,14},
    {"Level variation","level_var","%",0,100,8},
    {"Head diameter","diameter","%",75,125,100},{"Shell height","height","%",65,135,100},
    {"Belly width","belly","%",78,125,100},{"Shell material","shell","",0,5,0,shells},
    {"Head material","head","",0,3,0,skins},{"Skin mass","mass","%",60,160,100},
    {"Bending stiffness","rigidity","%",0,100,25},{"Bottom opening","port","%",0,100,82},
    {"Lug imbalance","split","%",0,100,12},
    {"Hand","hand","",0,2,0,hands},{"Contact area","area","%",0,100,49},
    {"Palm cup","cup","%",0,100,45},{"Finger snap","snap","%",0,100,55},
    {"Rebound","bounce","%",0,100,15},{"Slide speed","slide","%",0,100,50},
    {"Slap delay","slap_ms","ms",.3f,8,2.4f},
    {"Contact radius","contact","%",0,100,55},{"Hand release","release","ms",1,800,76},
    {"Hold before release","delay","ms",0,400,12},{"Final pressure","final","%",0,100,0},
    {"Release curve","curve","",0,2,2,curves},{"Release variation","release_var","%",0,100,8},
    {"Microphone","mic","",0,2,0,micTypes},{"Mic distance","distance","cm",4,100,22},
    {"Mic angle","axis","deg",0,85,21},{"Pan","pan","%",-100,100,0},
    {"Room send","send","%",0,100,24},{"Mic bleed","bleed","%",0,100,0},
    {"Mute","mute","",0,1,0,states},{"Solo","solo","",0,1,0,states},
    {"Articulation","art","",0,strokes-1,0,strokeNames},
    {"Contact","hit","",0,16777215,0},{"Vibration","energy","",0,1,0}
};
constexpr Control globals[]={
    {"Drums","count","",1,7,3,nullptr,true},{"Master","master","dB",-48,6,-3},
    {"Room return","return_level","%",0,100,30},{"Space","space","",0,2,1,rooms},
    {"Sympathetic resonance","coupling","%",0,100,5},{"Air temperature","temp","C",0,45,22},
    {"Stereo width","width","%",0,150,100},
    {"Tempo","tempo","BPM",45,240,98},{"Clock","clock","",0,2,0,clocks},
    {"Pattern","pattern","",0,5,0,grooves},{"Swing","swing","%",0,100,0},
    {"Microtiming","humanize","ms",0,22,1.5f},{"Alternation","accent","%",0,100,15},
    {"Aim drift","drift","%",0,100,11},{"Fatigue","fatigue","%",0,100,4},
    {"Velocity curve","velocity","%",0,100,48},{"Variation seed","seed","",1,9999,139,nullptr,true},
    {"Factory CCs","ccs","",0,1,1,states},{"Use edited pattern","edited","",0,1,0,states}
};
static_assert(std::size(fields)==stride&&std::size(globals)==globalEnd-slotsId);
inline int slots(const float* a){return int(a[slotsId]);}
constexpr int grid(int d,int step){return gridStart+32*d+step;}
constexpr int slotOf(int i){return i<slotsId?i/stride:-1;}
constexpr bool meter(int i){return (i>=ccMeter&&i<gestureStart)||(i<slotsId&&i%stride>=Hit);}
constexpr int defaultPan[]={-12,31,-42,50,-57,18,0};
inline Control spec(int i){
    if(i>=Executions::first)return {"Execution","execution","",0,float(Executions::high(i)),0,nullptr,true};
    if(i>=Depths::route)return {"Point shape","point_shape","",0,1,0,areaShapes};
    if(Depths::depth(i))return {"Variation","depth","%",0,100,0};
    if(i>=Gestures::total){
        int axis=(i-Gestures::total)%3;
        if(axis==2)return {"Target area","target_area","",0,3,0,nullptr,true};
        return {axis?"Strike Y":"Strike X",axis?"strike_y":"strike_x","",0,127,64,nullptr,true};
    }
    if(Gestures::selector(i))return {"Hand gesture","gesture","",0,Gestures::count,0,gestures::names};
    if(i>=Gestures::end)return {"Gesture steps","gesture_steps","",0,65535,0,nullptr,true};
    if(i<slotsId){
        int b=i/stride,f=i%stride;auto k=fields[f];
        if(f==Profile)k.start=b;
        if(f==Pan)k.start=defaultPan[b];
        return k;
    }
    if(i<globalEnd)return globals[i-slotsId];
    if(i<mapStart)return {"Pattern cell","cell","",0,131071,0,nullptr,true};
    if(i<ccMeter)return {"CC mapping","mapping","",0,131071,0,nullptr,true};
    return {"Feedback","meter","",0,16777215,0};
}
inline bool discrete(int i){auto k=spec(i);return k.integer||k.choices;}
inline float clean(int i,float v){
    auto k=spec(i);
    if(!std::isfinite(v))return k.start;
    return std::clamp(k.choices||k.integer?std::round(v):v,k.low,k.high);
}
inline const Drum& model(const float* p){return drums[int(p[Profile])];}
inline int wood(const float* p){return int(p[Wood])==0?int(model(p).shell):int(p[Wood])-1;}
inline int skin(const float* p){return int(p[Head])==0?int(model(p).skin):int(p[Head])-1;}
inline float diameter(const float* p){return model(p).diameter*p[Diameter]*.01f;}
inline float height(const float* p){return model(p).height*p[Height]*.01f;}
inline float pitch(const float* p){
    const float load[]={1,.91f,1.065f};
    return model(p).open*std::exp2(p[Tune]/12.f)*100/p[Diameter]*std::sqrt(100/p[Mass])*load[skin(p)]/load[model(p).skin];
}
inline int noteForAction(int n){return n>=phraseBase?phraseNote+n-phraseBase:firstNote+n;}
struct Mapping {int cc,field;};
constexpr Mapping factory[]={{1,Pressure},{20,Position},{21,Angle},{22,Release},{23,Delay},{24,FinalGrip},{25,Curve},{26,Art},{27,Hand},{28,Cup},{29,Snap},{10,Pan},{7,Volume}};
inline int mapTarget(int v){int i=v/128-1;return i>=0&&(i<globalEnd||Gestures::selector(i)||Depths::depth(i))&&!meter(i)?i:-1;}
inline int mapped(const float* a,int ch,int cc){
    for(int j=mapStart;j<ccMeter;j++)if(a[j]&&int(a[j])%128==cc)return mapTarget(int(a[j]));
    if(!a[FactoryCC]||ch>=slots(a))return -1;
    if(cc==gestures::cc&&Gestures::drum(ch)){
        int i=Gestures::id(ch);
        for(int j=mapStart;j<ccMeter;j++)if(mapTarget(int(a[j]))==i)return -1;
        return i;
    }
    for(auto m:factory)if(m.cc==cc){
        int i=baseFor(ch)+m.field;
        for(int j=mapStart;j<ccMeter;j++)if(mapTarget(int(a[j]))==i)return -1;
        return i;
    }
    return -1;
}
inline float ccValue(int i,int v){
    if(Gestures::selector(i))return Gestures::fromCC(v);
    auto k=spec(i);
    return clean(i,k.choices?std::floor((k.high+1)*v/128.f):k.low+(k.high-k.low)*v/127.f);
}
