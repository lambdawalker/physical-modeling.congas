// Shared drawing for the plug-in and the standalone.
void background(ui::Painter& g,int,bool)const{
    using namespace ui;
    g.fill({0,0,1120,800},backgroundColor);
    g.frame(viewport,well,12);
}
void piano(ui::Painter& g)const{
    using namespace ui;
    const auto p=keyboard();
    g.frame(ui::keyboard,well);
    for(bool raisedKey:{false,true})for(int j=0;j<p.count;j++){
        auto [r,black]=p.keys[j];
        if(black!=raisedKey)continue;
        int n=Piano::action(j);
        bool phrase=n>=phraseBase,unused=!phrase&&n/12>=slots(a);
        bool lit=phrase?int(a[phraseMeter])==n-phraseBase+1:age(played[n])<.19;
        bool chosen=!phrase&&n/12==current;
        int end=std::min(r.x+r.w,keys.x+keys.w);
        r.x=std::max(r.x,keys.x);r.w=end-r.x;
        if(r.w<3)continue;
        if(!black){r.x++;r.w-=2;}
        unsigned face=lit?amber:unused?(black?well:raised):black?well:phrase?teal:0xece6d9;
        unsigned accent=chosen?amber:teal;
        unsigned text=lit?ink:unused?muted:black?(phrase?paper:accent):ink;
        g.fill(r,unused?edge:lit?0xbf6c25:!black||chosen?accent:0x4e504f,3);
        g.fill({r.x,r.y,r.w,r.h-(black?2:5)},face,3);
        if(r.w<12)continue;
        int k=shortcut(n);
        char s[8]{};
        if(unused)s[0]='+';
        else if(k>=0)s[0]=letters[k];
        else if(n%12==0)snprintf(s,sizeof s,"%d",n/12+1);
        g.center({r.x,r.y+r.h-23,r.w,17},s,text,mono);
        if(!unused&&!phrase&&!black&&r.w>=19)g.center({r.x,r.y+r.h-40,r.w,15},shortNames[n%12?n%12:int(a[baseFor(n/12)+Art])],lit?ink:0x787266,smallBold);
    }
    if(p.limit){
        auto r=p.thumb();
        g.fill({keys.x,r.cy()-3,keys.w,6},surface,3);
        g.fill({r.x,r.cy()-5,r.w,10},0x424d51,5);
        for(int i:{-5,0,5})g.fill({r.cx()+i-1,r.cy()-3,2,6},teal,1);
    }
    g.frame(articulation,surface,10);
    g.text(32,663,"ARTICULATION",sand,smallBold);
    char label[32];snprintf(label,sizeof label,"DRUM %d",current+1);g.right(260,663,label,teal);
    int art=int(values()[Art]);
    g.button(articulationStep(0),"<");g.button(articulationStep(1),">");
    g.center(fire,strokeNames[art],paper,title);
    int selected=articulationTrack.pixel(art/double(strokes-1));
    g.fill({44,727,204,4},well,2);
    g.fill({44,727,selected-44,4},amber,2);
    for(int j=0;j<strokes;j++)g.fill({44+int(j*204./(strokes-1))-2,727,4,4},j<=art?amber:muted,2);
    g.fill({selected-8,721,16,16},well,8);g.fill({selected-6,723,12,12},amber,6);
    snprintf(label,sizeof label,"MIDI %d",36+current*12);g.text(32,763,label,sand,mono);
    g.right(260,763,mapped(a,current,26)==base()+Art?"CC 26":"Custom",teal);
}
void toolbar(ui::Painter& g)const{
    using namespace ui;
    constexpr const char* modes[]={"Natural","Impact","Modes","Slow motion"};
    const char* labels[]={"","","","",modes[pose.mode],pose.focus?"Show all":"Focus","Reset","Choke"};
    const bool enabled[]={threeD,pose.vibrate,pose.hands,pose.mics,false,pose.focus,false,false};
    for(int j=0;j<8;j++){
        auto r=toggle(j);int x=r.cx(),y=r.cy();
        if(j>3){g.button(r,labels[j],enabled[j]);continue;}
        g.button(r,"",enabled[j]);unsigned col=enabled[j]?ink:paper;
        auto line=[&](int a,int b,int c,int d){g.line(x+a,y+b,x+c,y+d,col,1.7);};
        if(j==0){
            for(int k:{-1,1}){
                line(0,-9,8*k,-5);line(8*k,-5,0,-1);line(8*k,-5,8*k,5);line(8*k,5,0,9);
            }
            line(0,-1,0,9);
        }else if(j==1){
            int h[]={2,6,3,9,4,6,2};
            for(int i=0;i<7;i++)line(3*i-9,-h[i],3*i-9,h[i]);
        }else if(j==2){
            for(int i=0;i<4;i++)line(-4+i*3,-7-2*(i==1)+2*(i==3),-4+i*3,1);
            g.fill({x-5,y,12,8},col,3);line(-9,-1,-4,5);
        }else{
            g.fill({x-3,y-9,7,11},col,3);
            for(int k:{-1,1}){line(k*6,-2,k*6,2);line(k*6,2,k*3,5);line(k*3,5,0,5);}
            line(0,5,0,9);line(-4,9,4,9);
        }
    }
    if(!threeD)for(int i=0;i<strokes;i++){
        auto r=flatPad(i);
        bool lit=(i==((int(values()[Hit])>>7)&15))&&age(hits[current])<.17;
        g.frame(r,lit?amber:surface,9,values()[Art]==i?teal:edge);
        g.center({r.x,r.y+20,r.w,30},shortNames[i],lit?ink:teal,title);
        g.center({r.x,r.y+56,r.w,26},strokeNames[i],lit?ink:paper);
    }
    char s[96];
    if(hover>=0){
        if(hover>=phraseBase)snprintf(s,sizeof s,"%s    /    Two bars    /    MIDI %d",grooves[hover-phraseBase],noteForAction(hover));
        else{
            int b=hover/12;
            int art=hover%12?hover%12:int(a[baseFor(b)+Art]);
            snprintf(s,sizeof s,"%s %d   /   %s   /   MIDI %d",b>=slots(a)?"Add drum":"Drum",b+1,strokeNames[art],noteForAction(hover));
        }
        g.text(32,532,s,amber,bold);
    }else{
        g.text(32,532,threeD?"Drag to rotate   /   Scroll to zoom   /   Right-click for slap":"Play a pad or press the letters on the keyboard",sand);
    }
    auto p=values();auto& d=model(p);
    snprintf(s,sizeof s,"%s   /   %.2f in   /   %.0f Hz",d.role,diameter(p),pitch(p));
    g.text(32,555,s,teal,mono);
    snprintf(s,sizeof s,"D%d   %s",current+1,strokeNames[int(p[Art])]);g.right(628,555,s,paper);
    if(a[phraseMeter])g.right(628,532,grooves[int(a[phraseMeter])-1],teal);
}
void steps(ui::Painter& g)const{
    using namespace ui;
    g.button(stepButton(0),bar?"Bar   2 / 2":"Bar   1 / 2");
    g.button(stepButton(1),grooves[int(a[Preset])]);
    g.button(stepButton(2),a[custom]?"Edited":"Factory",a[custom]);
    for(int b=0;b<maxSlots;b++){
        char tag[12];snprintf(tag,sizeof tag,"%d",b+1);
        g.text(679,193+29*b,tag,b==current?amber:muted,mono);
        for(int j=0;j<16;j++){
            int i=bar*16+j;
            auto r=cell(j,b);
            Step h=score(a,-1,b,i);
            bool on=b<slots(a)&&h.velocity;
            bool here=b==current&&step==i;
            g.frame(r,here?amber:on?teal:j%4?well:raised,4,a[stepMeter]==i+1?paper:edge);
            if(on)g.center(r,shortNames[h.art],ink);
        }
    }
    auto h=selectedStep();g.button(stepButton(3),h.velocity?strokeNames[h.art]:"Add open");
    g.button(stepButton(4),"Clear hit");g.button(stepButton(5),"Copy factory");
    for(int j=0;j<2;j++){
        auto r=stepTrack(j);char s[24];snprintf(s,sizeof s,j?"%+d ms":"%d",j?h.ms:h.velocity);
        g.text(r.x,r.y+15,j?"Timing":"Velocity",paper,bold);
        g.right(1088,r.y+15,s,amber);
        g.track(wideTrack,r.y+31,wideTrack.pixel(j?(h.ms+24)/48.:(h.velocity-1)/126.),amber);
    }
    g.button(audition,a[ClockMode]?"Stop":"Play loop",a[ClockMode]);
    g.button(exportMidi,"Drag or save MIDI");
}
void draw(ui::Painter& g,cuero::Pose&,bool,bool){
    using namespace ui;
    char s[120];
    auto p=values();
    g.text(22,39,"CUERO",amber,title);
    for(int i=0;i<3;i++)g.fill({86+5*i,26-i*3,3,14+i*3},teal,1);
    g.frame(profile,well,8);
    g.center(profileName,model(p).name,paper,bold);
    g.text(123,37,"<",teal,bold);g.text(316,37,">",teal,bold);
    g.button(minusDrum,"-");g.button(plusDrum,"+");
    for(int j=0;j<maxSlots;j++){
        auto r=ui::slot(j);bool chosen=current==j,used=j<slots(a);
        g.frame(r,chosen?teal:used?raised:surface,7,chosen?teal:edge);
        snprintf(s,sizeof s,used?"%02d":"+ %d",j+1);
        g.text(r.x+8,r.y+19,s,chosen?ink:used?paper:muted,mono);
        if(used){
            auto v=a+baseFor(j);
            snprintf(s,sizeof s,"%.2f in",diameter(v));g.text(r.x+8,r.y+36,s,chosen?ink:sand,smallBold);
            int w=int(std::clamp(v[Energy],0.f,1.f)*32);
            g.fill({r.x+45,r.y+10,32,7},chosen?0x318575:well,3);
            g.fill({r.x+45,r.y+10,w,7},amber,3);
        }
    }
    piano(g);
    g.frame(tabs,well);
    for(int j=0;j<10;j++){
        g.fill(tab(j),page==j?teal:surface,5);
        g.center(tab(j),names[j],page==j?ink:paper);
    }
    if(picking){
        g.frame({16,74,1088,498},well,12);
        g.text(32,103,"DRUM PROFILES",teal,bold);
        g.right(1086,103,"Click outside to close",sand);
        for(int i=0;i<drumCount;i++){
            auto& d=drums[menu[i]];bool on=p[Profile]==menu[i];auto r=choice(i);
            g.frame(r,on?raised:surface,7,on?teal:edge);
            g.fill({r.x+10,r.y+8,5,29},d.color,2);
            g.text(r.x+26,r.y+18,d.name,paper,bold);
            snprintf(s,sizeof s,"%s   /   %.2f in",d.role,d.diameter);
            g.text(r.x+26,r.y+36,s,sand);snprintf(s,sizeof s,"%.0f Hz",d.open);
            g.right(r.x+r.w-13,r.y+27,s,teal);
        }
        return;
    }
    toolbar(g);
    snprintf(s,sizeof s,"%s    /    DRUM %d    /    CH %d",names[page],current+1,current+1);
    g.text(665,99,s,sand,bold);
    g.button(mute,"Mute",p[Muted]);g.button(solo,"Solo",p[Solo]);
    g.frame(side,surface,11);
    if(page==8){steps(g);return;}
    if(page==9){
        snprintf(s,sizeof s,"Kit slot   %d / 8",slot);
        const char* labels[]={s,"Save kit","Load kit",a[FactoryCC]?"Factory controllers   /   On":"Factory controllers   /   Off",
            learn==-1?"MIDI Learn":"Cancel MIDI Learn","Clear MIDI assignments","Studio trio","Five-drum family","Stand trio","Reset to classic trio"};
        for(int j=0;j<10;j++)g.button(libraryRow(j),labels[j],j==4&&learn!=-1);
        g.text(679,549,message,teal);return;
    }
    for(int j=0;j<rows();j++){
        int i=id(j);auto k=spec(i);
        auto r=row(j,rows());float v=a[i];
        if(k.choices){
            snprintf(s,sizeof s,"%s   /   %s   >",k.name,k.choices[int(v)]);
            g.button({r.x,r.y+4,r.w,r.h-8},s,v&&(i==ClockMode||i==custom));continue;
        }
        int y=r.y+r.h-15;
        auto span=track(i);
        g.text(r.x,y-16,k.name,paper,bold);
        int cc=-1;
        for(auto m:factory)if(mapped(a,current,m.cc)==i)cc=m.cc;
        for(int n=mapStart;n<ccMeter;n++)if(mapTarget(int(a[n]))==i)cc=int(a[n])%128;
        if(cc>=0){
            snprintf(s,sizeof s,"CC %d",cc);g.text(r.x+g.measure(k.name,bold)+12,y-16,s,teal,mono);
        }
        if(i==base()+Tune)snprintf(s,sizeof s,"%.0f Hz  %+.1f",pitch(p),v);
        else if(i==base()+Diameter||i==base()+Height)snprintf(s,sizeof s,"%.2f in",i==base()+Diameter?diameter(p):height(p));
        else if(i==base()+Decay)snprintf(s,sizeof s,"%.2f s",v*model(p).decay*.01);
        else snprintf(s,sizeof s,(k.high<=10||i==Master||i==base()+Volume||i==Humanize)?"%.1f %s":"%.0f %s",v,k.unit);
        g.right(span.right+4,y-16,s,amber);
        g.track(span,y,span.pixel((v-k.low)/(k.high-k.low)),amber);
        if(!page){
            float amount=a[i+VTune-Tune];
            auto t=variation(j);
            g.fill(t,amount?teal:edge,7);g.fill({t.x+(amount?17:2),t.y+2,9,9},amount?ink:sand,4);
            snprintf(s,sizeof s,"Var %2.0f%%",amount);g.right(1089,y-16,s,amount?teal:muted);
            g.track(variationTrack,y,variationTrack.pixel(amount*.01),amount?teal:muted);
        }
    }
}
