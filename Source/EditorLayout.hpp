// SPDX-License-Identifier: MIT
#pragma once
#include "vendor/pulso/common/include/pm/ui/painter.hpp"

using Canvas = pm::ui::Canvas<1120, 800>;
namespace ui {
using pm::ui::Rect;
using pm::ui::Track;
using pm::ui::Type;
using enum pm::ui::Type;
using pm::ui::sizes;

constexpr unsigned backgroundColor=0x111619,surface=0x1c2225,well=0x0c0e11,raised=0x293135,
                   edge=0x374046,ink=0x132023,paper=0xededf1,sand=0xe0cdb6,
                   teal=0x56dfc4,amber=0xffb269,muted=0x99918a;

constexpr Rect profile{114,14,221,38},profileName{142,14,165,38};
constexpr Rect minusDrum{357,15,32,35},plusDrum{394,15,32,35};
constexpr Rect slot(int b){return {446+b*95,10,89,46};}
constexpr Rect viewport{16,74,628,498},stage{28,129,cuero::W,cuero::H};
constexpr Rect toggle(int j){
    constexpr int pos[]={28,74,120,166,212,382,484,571,632};
    return {pos[j],88,pos[j+1]-pos[j]-5,29};
}
constexpr Rect flatPad(int i){return {29+i%5*121,136+i/5*121,115,114};}
constexpr Rect caption{stage.cx()-130,stage.y+stage.h-39,260,31};
constexpr Rect tabs{16,584,1088,42};
constexpr Rect tab(int j){return {21+j*108,589,106,32};}
constexpr Rect articulation{16,638,260,146},articulationSlider{26,716,240,45};
constexpr Rect articulationStep(int i){return {30+202*i,677,30,30};}
constexpr Rect fire{64,677,164,30};
constexpr Rect keyboard{288,638,816,146},keys=keyboard.inset(8);
constexpr Rect rail{keys.x,keys.y+keys.h-16,keys.w,16};
constexpr Rect side{660,120,444,452},mute{954,79,70,30},solo{1030,79,72,30};
constexpr Rect row(int j,int count=7){return {674,129+j*(434/count),416,434/count-1};}
constexpr Rect cell(int j,int b){return {702+24*j,176+b*29,22,25};}
constexpr Rect stepButton(int i){return {674+140*(i%3),133+(i/3)*253,136,32};}
constexpr Rect stepTrack(int j){return {674,429+45*j,416,43};}
constexpr Rect audition{675,523,200,36},exportMidi{884,523,206,36};
constexpr Rect libraryRow(int j){return {674,131+40*j,416,34};}
constexpr Rect choice(int i){return {28+i/9*358,116+i%9*49,349,45};}
constexpr Track articulationTrack{44,248};
constexpr Track valueTrack{678,942},variationTrack{978,1086},wideTrack{678,1086};
inline constexpr pm::ui::Palette palette{well,raised,edge,ink,paper,teal};
using Painter = pm::ui::Painter<palette>;
} // namespace ui
