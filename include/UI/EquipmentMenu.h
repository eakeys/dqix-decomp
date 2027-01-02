#pragma once

#include "../Memory/SafeAllocator.h"
#include "../Graphics/SPRSprite.h"
#include "GridMenu.h"
#include "BGTextUIControl.h"
#include "../Resource/StringList.h"
#include "../Graphics/TextureArena.h"

// sizeof == 0x428c (usa)
// all code exists within overlay 5
class EquipmentMenu
{
public:
    // sizeof == 0x3c
    // exists at EquipmentMenu+1a34, highlights an object using corners
    class CornerCursor
    {
    public:
                   // [4] of SPRSprite, (??? - see 02075db0) or OBJSpriteSet::Metatile
        /* 0x00 */ void* graphics_;
        fix32_t unknown_4_;
        fix32_t unknown_8_;
        fix32_t unknown_c_;
        fix32_t unknown_10_;
        fix32_t unknown_14_;
        fix32_t targetX_;
        fix32_t targetY_;
        fix32_t targetWidth_;
        fix32_t targetHeight_;
        fix32_t currentX_;
        fix32_t currentY_;
        fix32_t currentWidth_;
        fix32_t currentHeight_;
        int drawZ_;

        void Reset();
        void Update(int numTicks);
        void Draw(int mode, unsigned short tint);

        void SetTargetPosition(fix32_t x, fix32_t y)
        {
            targetX_ = x + unknown_8_;
            targetY_ = y + unknown_10_;
        }

        void SetCurrentPosition(fix32_t x, fix32_t y)
        {
            currentX_ = x + unknown_8_;
            currentY_ = y + unknown_10_;
        }

        void SetTargetDimensions(fix32_t w, fix32_t h)
        {
            targetWidth_ =  w - unknown_8_ + unknown_c_;
            targetHeight_ = h - unknown_10_ + unknown_14_;
        }

        void SetCurrentDimensions(fix32_t w, fix32_t h)
        {
            currentWidth_ =  w - unknown_8_ + unknown_c_;
            currentHeight_ = h - unknown_10_ + unknown_14_;
        }

    private:
        // move exponentially towards the target in each channel, i.e. current
        // changes proportionally to (target - current) in each frame. rate describes
        // the constant of proportionality. once within threshold it snaps to target
        void UpdateChannel(fix32_t* target, fix32_t* current, fix32_t rate, fix32_t threshold);
    };

    SafeAllocator alloc_0_;
    SafeAllocator alloc_14_;
    SafeAllocator allocArray_28_[10];
    SafeAllocator allocArray_f0_[16];

    char unk_230[0x94 - 0x30];
    TextureArena textureArena_294_; // 02153b20
    TextureArena textureArenas_304_[24];
    TextureArena textureArena_d84_;
    char unk_df4[4];
    StringList stringList_df8_;
    char unk_e10[0x84 - 0x10];
    BGLayer bgLayer_e84_; // main BG1, used for background, box containing name & lvl and sort method
    BGLayer bgLayer_ea4_; // main BG2, used for background of grid menu/tabs
    BGLayer bgLayer_ec4_;
    // this is actually some bigger object. Its TU probably ends at 0205e034
    DualInputGridMenu dualGridMenu_ee4_;
    char unk_f7c[0xa0 - 0x7c];
    BGTextUIControl bgControls_fa0_[3];
    char unk_1240[4];
    char substruct_1244_[0x784]; // could be larger. see ov23:021dc488 and 021ddae4
    char unk_19c8[0xf4 - 0xc8];

    KeyInputGridMenu keyGridMenu_19f4_;

    CornerCursor cornerCursor_1a34_;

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
    char unk_2d90[0x3030 - 0x2d90]; // 24 == 0x18 items of size 0x1c
    SPRSprite spriteArray_3030_[24];
    SPRSprite sprite_3cf0_;

    char unk_3d78[0xb8 - 0x78];
    unsigned char unknown_3db8_;
    char unk_3db9[3];
    unsigned char maybeCurrentTab_3dbc_;
    char unk_3dbd[0xcc - 0xbd];
    // 0x800: sorting method text needs refresh
    // bit 16: curse jingle pending/playing
    int flags_3dcc_;
    char unk_3dd0[4];
    unsigned char sortingMethods_3dd4_[8];
    char unk_3ddc[0xf3 - 0xdc];
    unsigned char curseJingleStatus_3df3_;
    char unk_3df4[0x428c - 0x3df4];


public:
    // 0215a418, draws the 8 stacked boxes showing what the selected char is wearing
    void DrawOverviewBoxes();
    // 0215a620, submits rendered text for sorting method
    void DrawSortingMethodText();
    // 0215a720, draws background of grid menu & tabs
    void DrawGridMenuBackground();

    // 0215cb4c
    bool ProcessCurseJingle();
};