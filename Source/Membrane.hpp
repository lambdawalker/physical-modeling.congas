// SPDX-License-Identifier: MIT
#pragma once
#include "vendor/pulso/common/include/pm/dsp/modelling.hpp"
#include "vendor/pulso/common/include/pm/dsp/resonators.hpp"
#include "vendor/pulso/common/include/pm/dsp/radial_modes.hpp"
#include "Controls.hpp"
#include "vendor/pulso/common/include/pm/engines/strike/hand.hpp"
#include "vendor/pulso/common/include/pm/engines/strike/excitation.hpp"
namespace strikeHand = pm::engines::strike::hand;
#include "vendor/pulso/common/include/pm/dsp/variation.hpp"

namespace sound {
using pm::dsp::modes;
constexpr double pi=3.141592653589793;
inline double limit(double v){return std::clamp(v,0.,1.);}
inline double gain(double db){return std::exp(db*.11512925464970229);}
inline double shape(int j,double r){
    double x=std::clamp(r*64.,0.,63.999999);
    auto a=modes[j].shape;int k=int(x);
    return a[k]+(a[k+1]-a[k])*(x-k);
}
// Radius, area, energy, held contact, skin noise, direct membrane,
// high mode emphasis. Articulation-specific priors, not samples.
struct Strike {double r,area,power,hold,noise,tone,bright;};
constexpr Strike technique[]={
    {.59,.32,1,0,.20,1,.7},       // open
    {.23,.86,.87,.72,.14,.88,.38},// heel
    {.67,.14,.56,.57,.24,.63,.86},// toe
    {.77,.13,.98,.74,.57,.66,1.7},// closed slap
    {.08,.93,1,0,.10,1.18,.25},   // bass
    {.58,.38,.85,.92,.16,.90,.52},// muffled
    {.70,.12,.89,0,.57,.70,1.65},   // open slap
    {.63,.12,.28,.43,.18,.67,.68},// touch
    {.94,.09,.82,.1,.43,.48,1.75},// rim
    {.43,.98,0,1,0,0,0},          // choke
    {.48,.31,.96,.15,.20,1,.87},  // press and bend
    {.58,.30,.98,0,.23,.94,.78},  // flam
    {.8,.23,.90,1,.50,.31,1.62},  // muted slap
    {.99,.10,.87,.03,.32,.06,1.4},// shell
    {.39,.07,.72,.05,.08,.44,1.13}// friction
};
static_assert(std::size(technique)==strokes);
// Damped quadrature rotations. Changing pitch or loss preserves modal energy.
using Mode = pm::dsp::MembraneMode;
// Frequencies of three secondary modes, relative strike weights and
// transient drive for open tones. Heights are fitted through the contact
// model, so these weights need not equal the measured spectral ratios.
struct Voicing {double hz[3],weight[6],noise,rings=1;};
constexpr int firstFit=18;
constexpr Voicing fits[]={
    {{367,278,554},{.27,1.23,.6,.24,.31,.26},1},     // Studio low
    {{311,458,645},{.42,1,.8,.81,1.65,.58},3.0},
    {{627,480,943},{.37,1,.6,.52,.48,.32},2.2,.9},
    {{432,282,346},{.64,1,.65,.44,.64,.29},5.3,1.17},   // Stand quinto
    {{261,430,316},{1.2,1,.6,.16,.33,.18},5.6,1.21},
    {{217,357,303},{.96,1,.6,.41,.92,.38},4.9,1.19},
    {{300,463,423},{.28,1,.6,.23,.4,.12},3.1,1.07},   // Performer
    {{544,603,387},{.27,1,.6,.12,.28,.14},3.0},
    {{323,474,703},{.36,1,.6,.93,.97,.36},2.6}
};
static_assert(firstFit+std::size(fits)==drumCount);
inline const Voicing* fitted(const float* p){
    int i=int(p[Profile])-firstFit;
    return i>=0&&i<int(std::size(fits))?fits+i:nullptr;
}
struct Voice {
    pm::model::Emission radiation;
    pm::model::Response responseModel;
    double slideOffset=0;
    strikeHand::Aim strikePoint{};
    strikeHand::Location damper{},pressPoint{};
    void place(strikeHand::Location point,const float* p,double rate){
        damper=point;
        if(!alive)return;
        // Update only the loss weights, including while a previous hit rings.
        for(int j=0;j<16;j++)m[j].sensitivity=handLoss(j,p)/rate;
    }
    double handLoss(int j,const float* p)const{
        double r=modes[j].root/3.831706;
        double near=shape(j,contact);
        auto point=damper.face?damper:pressPoint;
        if(point.face){
            double radial=shape(j,strikeHand::Disk(point).radius());
            double loss=strikeHand::damping(point,j,modes[j].m,radial);
            return (28.+120*loss+6*r)*(.42+.011*p[Span]);
        }
        return (28.+120*near*near+6*r)*(.42+.011*p[Span]);
    }
    static constexpr int N=20;
    Mode m[N];
    unsigned rng=1,code=0;
    int age=0,count=0,alive=0,lastArt=0,later=0,brush=0,repeat=0;
    double laterWeight[N]{};
    double f0=0,tail=0,drift=0,amp=0,env=0,high=0,bite=0,air=0;
    double from=0,to=0,held=0,at=0,wait=0,length=0,aftertouch=0;
    double curve=0,grip=0,contact=0,stretch=0,tight=0,burst=0,hiPass=0,loPass=0;
    double phase=0,motion=0;
    bool left=false;
    double randSigned(){
        rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;
        return double(rng)/2147483648.-1.;
    }
    void seed(unsigned seed,int d){rng=(seed+7919u*(d+1))*2654435761u|1u;}
    void takeover(float value){
        from=grip;to=.01*value;at=0;wait=0;length=.005;curve=2;
    }
    void tune(const float* p,const float* a,double rate){
        const auto& d=model(p);
        auto fit=fitted(p);
        double port=.01*p[Port],ratio=p[Belly]*.01*d.belly;
        double speed=(331+.6*a[Temperature])/344.2;
        double hollow=wood(p)==Frame?.10:1.;
        // (1,1) sets the open pitch. Air loading lowers (0,1) and the
        // bottom opening contributes a second resonance. The remaining
        // radial roots approach the ideal membrane with bending dispersion.
        double scale=std::sqrt(30./height(p))*speed*1.17/ratio;
        double bass=f0*(.47+.068*port+.026*scale);
        double cavity=102*scale*std::sqrt(.14+.92*port)*std::sqrt(11.75/diameter(p));
        double imbalance=.00075*p[Split];
        for(int j=0;j<16;j++){
            auto& v=m[j];auto& b=modes[j];
            double r=b.root/3.831706;
            double hz=j==0?bass:f0*r*std::sqrt(1.+p[Rigidity]*.00086*(r*r-1));
            if(fit&&j>=3&&j<=5)
                hz=fit->hz[j-3]*f0/d.open*std::sqrt(1.+(p[Rigidity]-25)*.00086*(r*r-1));
            if(j==2)hz*=1+imbalance;
            if(j>2)hz*=1+imbalance*.18*std::sin(double(j)*2.7);
            double decay=tail*(j==0?.63:j==1?1.10:j==2?.86:.75/std::pow(r,1.16));
            if(fit&&j>=3&&j<=5)decay=tail*(j==3?.76:.55);
            if(j==0)decay*=.63+.47*port;
            v.tune(hz,decay,rate);
            v.sensitivity=handLoss(j,p)/rate;
        }
        m[16].tune(cavity,tail*(.26+.24*port),rate);
        m[17].tune(cavity*2.64,tail*.29,rate);
        constexpr double materialPitch[]={1,1.12,1.29,.92,1.42};
        double shell=455*materialPitch[wood(p)]*11.75/diameter(p)/ratio;
        m[18].tune(shell,.108+.012*wood(p),rate);
        m[19].tune(shell*2.72,.076,rate);
        m[16].sensitivity=m[17].sensitivity=62/rate;
        m[18].sensitivity=m[19].sensitivity=11/rate;
        air=hollow*(.22+.95*port);
    }
    void strike(const float* p,const float* a,int art,int velocity,double rate,strikeHand::Aim aim={}){
        auto point=aim.point;
        strikePoint=art==Choke?strikeHand::Aim{}:aim;
        double v=velocity/127.;
        ++count;
        const int action=art;
        const bool gesture=Gestures::direct(action);
        pressPoint={};
        if(art==Choke){
            for(auto& q:m)q.loss=std::min(q.loss,std::exp(-850/rate));
            later=brush=0;env=0;alive=std::min(alive,int(rate*.024));lastArt=Choke;
            code=gestures::feedback(count,false,0,Choke,velocity);return;
        }
        constexpr int source[]={Open,Bass,Heel,Tip,OpenSlap,Press,Rub};
        if(gesture)art=source[action-gestures::flat];
        if(point.face){
            if(point.face==strikeHand::shell)art=ShellTap;
            else if(point.face==strikeHand::rim)art=Rim;
            else if(art==ShellTap||art==Rim)art=Open;
        }
        auto h=technique[art];
        auto fit=fitted(p);
        if(gesture){
            const auto& hand=technique[source[action-gestures::flat]];
            h=gestures::contact(hand,h,technique[Open].r,art==Rim||art==ShellTap);
        }
        bool slap=gesture?action==gestures::slap:art==Slap||art==OpenSlap||art==MutedSlap;
        if(age>rate*.45||!alive)repeat=0;
        left=p[Hand]?p[Hand]==1:gesture?!(count&1):art==Heel||art==Tip?true:slap?false:!(count&1);
        drift=drift*.63+randSigned()*.37;
        double fatigue=std::min(1.,repeat++/18.);
        double side=left?-1:1;
        auto vary=[&](int field,int depth){
            const auto& k=fields[field];
            return pm::dsp::varied(p[field],k.low,k.high,p[depth],randSigned());
        };
        // Apply level to the impulse mix, keeping membrane stretch independent of fader gain.
        const double level=gain(vary(Volume,VVolume)-p[Volume]);
        double force=std::pow(v,.38+.013*a[VelocityCurve])*(1+side*a[Accent]*.0025)
                    *(1-fatigue*a[Fatigue]*.004);
        // Two hands alternate their contact patches, with slow drift and
        // independent timing/position errors on top of velocity.
        double r=std::clamp(h.r+(vary(Position,VPosition)-50)*.0085
                   +.002*a[Drift]*drift+.00042*side*a[Accent],.018,.987);
        if(point.face)r=point.face==strikeHand::head?
            .987*strikeHand::Disk(point).radius():.875+.108*point.y/127.;
        if(action==gestures::press){
            // Reapply the user's pressure envelope to the ringing head.
            // Do not excite the air, shell or a neighboring drum.
            pressPoint=point.face==strikeHand::head?point:strikeHand::Location{};
            contact=r;
            if(alive)for(int j=0;j<16;j++)m[j].sensitivity=handLoss(j,p)/rate;
            held=at=0;
            grip=from=.01*p[Pressure];to=.01*p[FinalGrip];
            wait=.001*p[Delay];length=.001*p[Release];curve=p[Curve];
            code=gestures::feedback(count,left,int(r*255),action,velocity);
            return;
        }
        double angle=std::clamp(vary(Angle,VAngle)*pi/180.,0.,1.48);
        double firmness=limit(.01*vary(Firm,VFirm)+.24*(v-.6));
        double area=h.area*(.35+.013*p[Span])*(1.13-.49*std::sin(angle));
        double cup=.01*p[Cup],snap=.01*p[Snap];
        // The editor displays tuning in Hz. The +/-12 st limits are half and twice the reference.
        const double nominal=pitch(p),reference=nominal*std::exp2(-p[Tune]/12.);
        f0=pm::dsp::varied(nominal,.5*reference,2*reference,p[VTune],randSigned());
        tail=model(p).decay*.01*vary(Decay,VDecay);
        tail*=skin(p)==Thick?.87:skin(p)==Fibre?1.09:1.;
        if(fit)tail*=fit->rings;
        contact=p[Contact]*.01;
        tune(p,a,rate);
        grip=from=.01*vary(Pressure,VPressure);
        held=h.hold;to=p[FinalGrip]*.01;
        wait=.001*p[Delay];length=.001*vary(Release,ReleaseVar);
        curve=p[Curve];at=0;
        stretch=(.007+.039*v*v)*force/(.7+area);
        tight=std::exp(-1./(.024*rate));
        age=0;alive=int(rate*std::clamp(1.7*tail+.6,1.,5.));lastArt=art;
        double power=force*h.power*level;
        double tone=power*(art==Open?1.32:1.)*h.tone*(1-.24*grip);
        // Spatially integrate the fingertip footprint and project two
        // separated contacts onto signed, persistent mode states.
        double azimuth=side*(.42+.46*angle);
        strikeHand::Fingers pads(aim,area);
        if(point.face)azimuth=point.face==strikeHand::head?
            strikeHand::Disk(point).angle():strikeHand::tau*(point.x/127.-.5);
        double edge=point.face==strikeHand::head?
            pm::engines::strike::edgeOverlap(1-r,.06+.17*area):0;
        double rotation=point.face==strikeHand::head?aim.rotation():0.;
        double normal=(.96-.23*std::sin(angle));
        later=int(rate*.001*(art==Flam?19+19*(1.-p[Rebound]*.01):
                   slap?p[SlapDelay]*(1.21-.37*v):8+.22*p[Rebound]));
        double second=art==Flam?.90:slap?.61+.77*snap:p[Rebound]*.0024;
        for(int j=0;j<N;j++){
            double weight,another;
            if(j<16){
                int n=modes[j].m;
                auto coupling=[&](double pos,double phi){
                    double proj=j==2?std::sin(phi):std::cos(phi*n+.15*n);
                    if(fit&&j==3)proj=.82+.15*std::cos(2*phi);
                    if(j==2)proj*=.61;
                    return shape(j,pos)*proj;
                };
                double roll=std::exp(-.013*area*(modes[j].root*modes[j].root)*(1.36-.65*firmness));
                double distribution=j==0?(.49+.43*cup):j<3?1.12:
                    (.55+firmness)*h.bright*1.42/std::pow(modes[j].root/3.83,1.16);
                if(fit&&art==Open)distribution*=j<6?fit->weight[j]:.52;
                double amp=tone*roll*distribution;
                weight=amp*(point.face==strikeHand::head?pads.project(coupling):coupling(r,azimuth))*normal;
                another=amp*coupling(limit(r+(slap?-.146:.058)),azimuth+.31+rotation)*(slap&&j>2?1.72:.88);
            }else if(j<18){
                weight=tone*air*(.29+.61*cup)*(1-.84*r)*(j==16?.85:.28);
                another=weight*.64;
            }else{
                constexpr double color[]={1,1.17,1.38,.80,.58};
                weight=power*color[wood(p)]*(j==18?1:.48)*(art==ShellTap?1.21:art==Rim?.66:.068*r);
                if(point.face==strikeHand::shell||point.face==strikeHand::rim)
                    weight*=strikeHand::wallMode(point,j-18);
                weight+=edge*power*(j==18?.34:.24);
                another=weight*.64;
            }
            // Never accumulate inaudible aliased motion above Nyquist.
            double band=limit((rate*.485-m[j].hz)/(.10*rate));
            m[j].y-=weight*band*(slap?.72:1.);
            laterWeight[j]=second*another*band;
        }
        double brightness=(.27+.8*firmness)*(.65+.6*v)*(.8+.45*std::sin(angle));
        high=1-std::exp(-2*pi*std::min(rate*.41,1400+brightness*6500)/rate);
        bite=1-std::exp(-2*pi*(slap?1680:610)/rate);
        amp=h.noise*power*(art==Open&&fit?fit->noise:1.)*(.33+brightness)*(slap?.67+.75*snap:1.);
        env=amp*(slap?.61:1.);
        burst=std::exp(-1./(rate*(.0021+(slap?.005:.0016)+.0029*area)));
        if(fit&&art==Open&&int(p[Profile])>=21)
            burst=std::exp(-1./(rate*(.006+.003*area)));
        slideOffset=0;
        brush=(gesture?action==gestures::rub:art==Rub)?int(rate*(.28-.0015*p[Slide])):0;
        code=gestures::feedback(count,left,int(r*255),gesture?action:art,velocity);
    }
    void couple(double impulse,const float* p,const float* a,double rate){
        if(!alive){held=grip=length=stretch=0;lastArt=Open;f0=pitch(p);tail=model(p).decay*p[Decay]*.01;contact=.01*p[Contact];tune(p,a,rate);alive=int(.6*rate);}
        m[0].y-=impulse;m[1].y-=.52*impulse;
    }
    double tick(const float* p,double rate){
        if(!alive)return 0;
        if(later>0&&!--later){
            for(int j=0;j<N;j++)m[j].y-=laterWeight[j];
            env+=amp*(lastArt==Flam?.85:lastArt==Slap||lastArt==OpenSlap||lastArt==MutedSlap?.84:.0014*p[Rebound]);
        }
        at+=1./rate;
        if(at>=wait&&length>0){
            // Only the loss changes. An opened hand cannot recover energy.
            double u=limit((at-wait)/length);
            if(curve==1)u=1-(1-u)*(1-u)*(1-u);
            if(curve==2)u=u*u*(3-2*u);
            grip=from+(to-from)*u;
            if(u>=1)length=0;
        }
        double slide=std::clamp(p[Slide]+slideOffset,0.,100.);
        double t=age/rate;
        double clamp=held;
        if(lastArt==Heel||lastArt==Tip||lastArt==Touch)
            clamp*=std::max(0.,1-t*7);
        double pressure=limit(grip+clamp+aftertouch);
        double loss=pressure*std::sqrt(pressure);
        double bend=stretch+(lastArt==Press?(.17+.002*slide)*std::min(1.,t*(4+.08*slide)):0)+.042*grip;
        stretch*=tight;
        double transient=0;
        if(brush>0||env>.000001){
            double white=randSigned();
            loPass+=high*(white-loPass);hiPass+=bite*(loPass-hiPass);
            transient=(loPass-hiPass)*env;env*=burst;
            if(brush>0)bend+=gestures::friction(brush,phase,rate,slide,amp,m[1].y,env);
        }
        double x=transient;
        radiation={transient,0,0,0};
        for(int j=0;j<N;j++){
            auto& mode=m[j];
            responseModel.rotate(mode.x,mode.y,j,-mode.s);
            double part=mode.tick(loss,j<16?std::min(.35,bend):0.);
            x+=part;
            if(!j)radiation.port+=part;
            else if(j<16)radiation.body+=part;
            else radiation.shell+=part;
        }
        motion=std::max(motion*(1.-32/rate),std::abs(x));
        if(!--alive){for(auto& q:m)q.x=q.y=0;motion=0;}
        ++age;
        return x;
    }
};
}
