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
        pm::ui::noteName(g,r,noteForAction(n),black,lit?ink:unused?muted:black?paper:0x454e50,!unused&&!phrase);
        int k=shortcut(n);
        char s[8]{};
        if(unused)s[0]='+';
        else if(k>=0)s[0]=letters[k];
        else if(n%12==0)snprintf(s,sizeof s,"%d",n/12+1);
        g.center({r.x,r.y+r.h-19,r.w,15},s,text,mono);
        if(!unused&&!phrase&&!black&&r.w>=19)g.center({r.x,r.y+r.h-31,r.w,12},shortNames[n%12?n%12:int(a[baseFor(n/12)+Art])],lit?ink:0x787266,tiny);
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
    int i=base()+Art;
    articulationDial.paint(g,input,i,art,0,strokes-1,{},controller(i));
    snprintf(label,sizeof label,"MIDI %d",noteForAction(current*12));
    g.center({162,719,90,24},label,sand,mono);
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
    for(int j=0;j<2;++j){
        auto r=stepControl(j);
        g.text(679,r.cy()+5,j?"Timing":"Velocity",paper,bold);
        stepDial(r).paint(g,input,total+j,j?h.ms:h.velocity,j?-24:1,j?24:127,{j?"ms":""});
    }
    g.button(audition,a[ClockMode]?"Stop":"Play loop",a[ClockMode]);
    g.button(exportMidi,"Drag or save MIDI");
}
void draw(ui::Painter& g,cuero::Pose&,bool,bool){
    using namespace ui;
    char s[120];
    auto p=values();
    pm::ui::brand(g,"CUERO",model(p).name);
    g.button(minusDrum,"-");g.button(plusDrum,"+");
    rackSlots.arrows(g);
    for(int j=rackSlots.first;j<rackSlots.first+rackSlots.visible;++j){
        auto v=a+baseFor(j);
        rackSlots.draw(g,j,current,slots(a),codes[int(v[Profile])],v[Energy]);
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
    if(!page)pm::ui::playGrid(g,input,learn!=-1?"MIDI Learn active":nullptr);
    for(int j=0;j<rows();++j){
        int i=id(j);auto k=spec(i);auto r=row(j,rows());
        if(k.choices){
            snprintf(s,sizeof s,"%s    /    %s    >",k.name,k.choices[int(a[i])]);
            g.button({r.x,r.y+4,r.w-82,r.h-8},s,a[i]&&(i==ClockMode||i==custom));
            input.badge(g,{r.x+r.w-68,r.cy()-11,63,22},i,controller(i));
            continue;
        }
        if(!page){
            int var=i+VTune-Tune;
            pm::ui::pairTitle(g,j,k.name,a[var]>0);
            playDial(j,true).paint(g,input,var,a[var],0,100,{"%"},controller(var),teal);
        }else g.text(r.x,r.cy()+5,k.name,paper,bold);
        auto dial=page?rowDial(r):playDial(j);
        dial.paint(g,input,i,a[i],k.low,k.high,units(i),controller(i),i==base()+ReleaseVar?teal:amber);
    }
}
