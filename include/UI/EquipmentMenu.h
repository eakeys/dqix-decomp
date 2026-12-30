#pragma once

#include "../Memory/SafeAllocator.h"
#include "../Graphics/SPRSprite.h"
#include "GridMenu.h"
#include "BGTextUIControl.h"

// sizeof == 0x428c (usa)
// all code exists within overlay 5
class EquipmentMenu
{
public:
    SafeAllocator alloc_0_;
    SafeAllocator alloc_14_;
    SafeAllocator allocArray_28_[10];
    SafeAllocator allocArray_f0_[16];

    char unk_230[0xee4 - 0x230];
    DualInputGridMenu dualGridMenu_ee4_; // see 02159904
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
    unsigned char unknown_3dbc_;
    char unk_3dbd[0x428c - 0x3dbd];


public:
    // 0215a418, draws the 8 stacked boxes showing what the selected char is wearing
    void DrawOverviewBoxes();
};