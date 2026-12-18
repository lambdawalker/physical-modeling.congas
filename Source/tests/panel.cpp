// SPDX-License-Identifier: MIT
#include <cassert>
#include <chrono>
#include "Patterns.hpp"
#include "Art.hpp"
#include "vendor/pulso/common/include/pm/ui/storage.hpp"
struct MidiDrag {void start(const char*){}};
#include "Panel.hpp"
int main(){
    Workshop p;
    auto write=[&](int i,float f){p.feedback(i,clean(i,f));};
    auto click=[&](ui::Rect r,bool right=false){
        p.down(r.cx(),r.cy(),right,-1,write);p.up(r.cx(),r.cy(),write);
    };
    assert(p.letter('Q')==0&&p.letter('p')==Choke&&p.letter('m')==phraseBase+5);
    for(int i=0;i<drumCount;i++){
        if(i)assert(std::strcmp(drums[menu[i-1]].name,drums[menu[i]].name)<0);
        click(ui::profileName);assert(p.picking);
        auto r=ui::choice(i);
        assert(r.x+r.w<Canvas::width&&r.y+r.h<=ui::viewport.y+ui::viewport.h);
        click(r);assert(p.a[Profile]==menu[i]&&!p.picking);
    }
    click(ui::slot(6));assert(p.current==6&&p.shift>0&&p.letter('q')==72);
    assert(p.letter('a')<0);
    int shift=p.shift;
    assert(p.down(390,715,false,-1,write)<0);
    assert(p.up(715,715,write)<0&&p.shift<shift);
    p.down(44,730,false,-1,write);p.move(248,730,write);p.up(248,730,write);
    assert(int(p.values()[Art])==Rub);
    click(ui::tab(8));click(ui::cell(1,6));assert(p.a[custom]&&p.selectedStep().art==Rub);
    click(ui::stepButton(0));click(ui::cell(1,6));
    assert(p.step==17&&p.selectedStep().velocity==100);
    p.saveMidi();FILE* f=std::fopen(p.file,"rb");
    char magic[4];assert(f&&std::fread(magic,1,4,f)==4&&std::memcmp(magic,"MThd",4)==0);
    std::fclose(f);
    p.kit(1,write);p.kit(6,write);assert(slots(p.a)==3&&p.a[Profile]==19);
    p.kit(8,write);assert(p.a[Profile]==22);
    p.kit(2,write);assert(slots(p.a)==7&&p.a[custom]&&int(p.a[baseFor(6)+Art])==Rub);
    p.learn=Position;p.feedback(ccMeter,49*128+112);p.learnCC(write);
    assert(mapped(p.a,0,49)==Position&&mapped(p.a,0,20)<0);
    p.scene(p.pose);cuero::Mesh mesh;mesh.build(p.pose);
    assert(!mesh.triangles.empty()&&mesh.ids.size()*3==mesh.triangles.size());
    for(auto v:mesh.triangles)assert(std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z));
    std::puts("Picker, key range, slider, kit, CC Learn, grid, MIDI export and geometry passed");
}
