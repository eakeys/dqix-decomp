#pragma once

#include <globaldefs.h>
#include "Vector.h"
#include "../Memory/SafeAllocator.h"

// sizeof == 0x88.
// A 2D (animated) sprite rendered using the 3D engine.
// Has an inline constructor that gets emitted at 0201c0e8 and a destructor
// emitted at 0201c108 (usa), calling Reset() and Release() respectively
class SPRSprite
{
public:
    typedef char AnimationName[30];
    // Has an inline constructor and destructor that each call Reset(),
    // doesn't appear to be emitted anywhere
    struct Names
    {
        int count;
        AnimationName* array;

        void Reset();
        void Allocate(int count, SafeAllocator* alloc);
        // gets the index in the array matching the name, or
        // 0 if no match found
        int Find(const char* str);
    };

    // sizeof == 0xc
    struct Frame
    {
        int nextFrameIdx;
        int duration;
        int textureIndex;
    };

    // sizeof == 8
    struct SpriteAnimation
    {
        unsigned int numFrames;
        Frame* frames;
    };

    // sizeof == 8
    struct TexturePiece
    {
        unsigned int vramOffset;
        // log_2(width/8) in low 4 bits, log_2(height/8) in upper 4
        unsigned short logDimensions;
        // x in low 8 bits, y in high 8.
        // y = 0 here means aligned to the *bottom* of the texture
        // (happens when the file holds a y-value of (tex height) - (piece height))
        unsigned short position;
    };

    struct Texture
    {
        unsigned char width;
        unsigned char height;
        unsigned char numPieces;
        char pad_3[1];
        TexturePiece* pieces;
    };

    /* 0x00 */ int polygonID_;
               // probably only supports formats 3 (16-color) and 4 (256-color)?
    /* 0x04 */ unsigned short textureFormat_;
    /* 0x06 */ unsigned short numTextures_;
    /* 0x08 */ Texture* textures_;
    /* 0x0c */ SpriteAnimation* animations_;
    /* 0x10 */ unsigned int paletteVRAMOffset_;
    /* 0x14 */ Names animationNames_;
    /* 0x1c */ Vector3fix position_;
    /* 0x28 */ Vector3fix rotation_;
    /* 0x34 */ Vector3fix scale_;
    /* 0x40 */ char unk_40[0x30];
    /* 0x70 */ int currentFrameIdx_;
    /* 0x74 */ int animationIdx_;
    /* 0x78 */ int frameStartTimestamp_;
    /* 0x7c */ unsigned int currentFrameDuration_;
    /* 0x80 */ unsigned short tint_;
    /* 0x82 */ short alpha_;
    /* 0x84.0 */ unsigned char initialized_ : 1;
    /* 0x84.1 */ unsigned char unknown_84_1_ : 1;
    /* 0x84.2 */ unsigned char unknown_84_2_ : 1;
    /* 0x84.3 */ unsigned char pad_84_upper : 5;

    void Reset();
    void Release();

    void Update();

    void DrawAnimatedWithRotation(bool transparent0);
    void DrawAnimatedNoRotation(bool transparent0);
    
    void DrawTextureScaleRotateTranslate(int index, bool transparent0);
    void DrawTextureScaleTranslate(int index, bool transparent0);
    void DrawTextureStatic(int index, bool transparent0);
    void DrawTexturePiece(TexturePiece* image, bool transparent0);

    void SetAnimation(int idx);
    void SetAnimationRandomTime(const char* name);

    unsigned char GetCurrentTextureHeight() const;
    unsigned char GetCurrentTextureWidth() const;

    unsigned char GetTextureHeight(int idx) const;
    unsigned char GetTextureWidth(int idx) const;

    // loads from data/ani/<name>
    void LoadAnimationFromFile(const char* name, SafeAllocator* alloc);
    void LoadFromSPR(const void* data, unsigned int length, SafeAllocator* alloc);
    void LoadFromSPR(const void* data, SafeAllocator* alloc);
    void AllocateTextureImage(TexturePiece* into, const void* data, unsigned int length, SafeAllocator* alloc);
    void AllocateTexturePalette(const void* data, unsigned int length, SafeAllocator* alloc);

    void CloneTo(SPRSprite* out);
};