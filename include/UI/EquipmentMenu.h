#pragma once

#include "../Memory/SafeAllocator.h"
#include "../Graphics/SPRSprite.h"
#include "GridMenu.h"
#include "BGTextUIControl.h"
#include "../Resource/StringList.h"

// sizeof == 0x428c (usa)
// all code exists within overlay 5
class EquipmentMenu
{
public:
    SafeAllocator alloc_0_;
    SafeAllocator alloc_14_;
    SafeAllocator allocArray_28_[10];
    SafeAllocator allocArray_f0_[16];

    char unk_230[0xdf8 - 0x230];
    StringList stringList_df8_;
    char unk_e10[0x84 - 0x10];
    BGLayer bgLayer_e84_; // main BG1, used for background, box containing name & lvl and sort method
    BGLayer bgLayer_ea4_; // main BG2, used for background of grid menu/tabs
    BGLayer bgLayer_ec4_;
    // this is actually some bigger object with e.g. func_0205d794 as a member function
    DualInputGridMenu dualGridMenu_ee4_;
    char unk_f7c[0xa0 - 0x7c];
    BGTextUIControl bgControls_fa0_[3];
    char unk_1240[0x19f4 - 0x1240];

    KeyInputGridMenu keyGridMenu_19f4_;

    char unk_1a34[0x70 - 0x34];

    // 0-3: green highlight corners
    // 4: edge piece of overview box (left, mirrored for right)
    // 5: middle piece of overview box
    // 6: background square for overview box, no icon
    // 7-14: background square for weapon/shield/... 
    // 15-25: same as above but highlighted
    // 26-29: blue highlight corners
    // 30-33: yellow highlight corners
    // 34: another background square?
    // 35: a version of the equipped icon
    SPRSprite spriteArray_1a70_[36];
    char unk_2d90[0x3030 - 0x2d90];
    SPRSprite spriteArray_3030_[24];
    SPRSprite sprite_3cf0_;

    char unk_3d78[0xb8 - 0x78];
    unsigned char unknown_3db8_;
    char unk_3db9[3];
    unsigned char maybeCurrentTab_3dbc_;
    char unk_3dbd[0xcc - 0xbd];
    // 0x800: sorting method text needs refresh
    int bgDirtyFlags_3dcc_;
    char unk_3dd0[4];
    unsigned char sortingMethods_3dd4_[8];
    char unk_3ddc[0x428c - 0x3ddc];


public:
    // 0215a418, draws the 8 stacked boxes showing what the selected char is wearing
    void DrawOverviewBoxes();
    // 0215a620, submits rendered text for sorting method
    void DrawSortingMethodText();
    // 0215a720, draws background of grid menu & tabs
    void DrawGridMenuBackground();
};