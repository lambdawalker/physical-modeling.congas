// SPDX-License-Identifier: MIT
#pragma once
#include "Controls.hpp"
// Two bars of sixteenths. A positive or negative offset moves one hit
// without changing the pulse. The GUI, transport and MIDI writer share this.
struct Step {
    int art=0,velocity=0,ms=0;
    int pack()const{return velocity?(art&15)+16*velocity+2048*(ms+24):0;}
};
inline Step unpack(int x){return x?Step{std::min(x%16,int(strokes-1)),x/16%128,std::clamp(x/2048-24,-24,24)}:Step{};}
inline Step factoryStep(int pattern,int d,int s,int count){
    int t=s%16,bar=s/16;
    if(pattern==2){bar=1-bar;pattern=1;}
    if(pattern==5){
        // Guaguanco study. Offbeat low answers and a short high call.
        if(d==1&&((!bar&&(t==6||t==12))||(bar&&(t==4||t==10||t==14))))return {Open,105};
        if(d==2){
            if(!bar&&(t==3||t==9))return {Tip,72};
            if(bar&&(t==7||t==12||t==15))return {t==12?OpenSlap:Open,t==12?116:96};
        }
        if(d)return {};
        switch(t){
            case 0:return {Bass,87};case 3:return {Touch,53};case 4:return {Slap,105};
            case 6:return {Heel,62};case 8:return {Tip,68};case 10:return {Muffled,78};
            case 11:return {Open,100};case 14:return {Open,94};
        }
        return {};
    }
    if(pattern==3){
        if(t==0||t==8)return d==0?Step{Bass,90}:Step{};
        if(t==4||t==12)return d==0?Step{Slap,88}:Step{};
        if(t==6||t==14)return d==(t==14&&count>1)?Step{Open,101}:Step{};
        if(t==2||t==10)return d==0?Step{Tip,48}:Step{};
        return {};
    }
    if(pattern==4){
        if(t==11&&bar&&d==0)return {Tip,54};
        if(t==14&&count>1)return d==1?Step{Open,104}:Step{};
    }
    if(pattern==1&&bar&&count>1&&(t==6||t==8))return d==1?Step{Open,t==6?114:94}:Step{};
    if(d||s%2)return {};
    constexpr Step marcha[]={{Heel,65},{Tip,63},{Slap,110},{Tip,61},{Heel,69},{Tip,60},{Open,109},{Open,97}};
    return marcha[t/2];
}
inline Step score(const float* a,int pattern,int drum,int step){
    if(pattern<0&&a[custom]){
        Step h=unpack(int(a[grid(drum,step)]));
        if(h.velocity)h.art=Gestures::decode(a,drum,step,h.art);
        return h;
    }
    return factoryStep(pattern<0?int(a[Preset]):pattern,drum,step,slots(a));
}
inline double stepTime(const float* a,Step h,int d,int s,double bpm){
    // Positive swing delays the second eighth in each quarter.
    unsigned z=unsigned(a[Seed])*7919u+unsigned(37*d+173*s);
    z=(z^(z>>16))*0x7feb352du;z=(z^(z>>15))*0x846ca68bu;
    double jitter=(int(z%2001)-1000)*.001;
    return std::clamp(s+((s&2)?a[Swing]*.006:0.)+(h.ms+jitter*a[Humanize])*bpm/15000.,0.,31.98);
}
