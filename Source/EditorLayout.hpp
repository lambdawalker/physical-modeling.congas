// SPDX-License-Identifier: MIT
#pragma once
#include "vendor/pulso/common/include/pm/ui/piano.hpp"

using Canvas = pm::ui::Canvas<1120, 800>;
namespace ui {
using pm::ui::Rect;
using pm::ui::Track;
using pm::ui::Type;
using enum pm::ui::Type;
using pm::ui::sizes;

using namespace pm::ui::theme;
using pm::ui::profile;
using pm::ui::profileName;
using pm::ui::playDial;
using pm::ui::rowDial;
constexpr auto articulationDial=pm::ui::dockChoice();
using pm::ui::stepDial;
using Painter=pm::ui::theme::Brush;
constexpr Rect minusDrum{357,15,32,35},plusDrum{394,15,32,35};
constexpr Rect viewport{16,74,628,498},stage{28,129,cuero::W,cuero::H};
constexpr Rect toggle(int j){
    constexpr int pos[]={28,74,120,166,212,382,484,571,632};
    return {pos[j],88,pos[j+1]-pos[j]-5,29};
}
constexpr Rect flatPad(int i){return {29+i%5*121,136+i/5*121,115,114};}
constexpr Rect caption{stage.cx()-130,stage.y+stage.h-39,260,31};
constexpr Rect tabs{16,584,1088,42};
constexpr Rect tab(int j){return {21+j*98,589,96,32};}
using pm::ui::Piano;
constexpr Rect articulation=Piano::articulation,fire=pm::ui::dockName;
constexpr Rect articulationStep(int i){return pm::ui::dockArrow(i);}
constexpr Rect keyboard=Piano::frame,keys=Piano::area,rail=Piano::rail;
constexpr Rect side{660,120,444,452},mute{954,79,70,30},solo{1030,79,72,30};
constexpr Rect row(int j,int count=7){return {674,129+j*(434/count),416,434/count-1};}
constexpr Rect cell(int j,int b){return {702+24*j,176+b*29,22,25};}
constexpr Rect stepButton(int i){return {674+140*(i%3),133+(i/3)*253,136,32};}
constexpr Rect stepControl(int j){return {760,428+46*j,183,44};}
constexpr Rect audition{675,523,200,36},exportMidi{884,523,206,36};
constexpr Rect libraryRow(int j){return {674,131+40*j,416,34};}
constexpr Rect choice(int i){return {28+i/9*358,116+i%9*49,349,45};}

// Display codes follow stored profile IDs, independently of menu ordering.
constexpr const char* codes[]={
    "CL CON","CL TUM","CL QUI","GAL REQ","PAL SUP","FLT TUM",
    "CMP 11","ASH REQ","ASH QUI","ASH CON","ASH TUM","BAH 10",
    "SOL QUI","SOL CON","SOL TUM","MAT 12","HAV 13.5","PKT 8",
    "STU LOW","STU MID","STU HI","STD QUI","STD CON","STD TUM",
    "PRF 12.5","PAT QUI","STG CON",
};
static_assert(std::size(codes)==drumCount);
constexpr pm::ui::Slots strip{{446,10,659,46},maxSlots,7};
constexpr Rect slot(int i){return strip.cell(i);}
} // namespace ui
