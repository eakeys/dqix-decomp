#include "UI/EquipmentMenu.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Graphics.h"
#include "Graphics/OBJSpriteSet.h"

extern char data_02109bf4[];

extern const unsigned char data_ov005_0215cc1c[8];

extern "C"
{
    CharacterCustomizationData* func_02052e14(PartyMember*);

    // some drawing technique, probably using a 2D BG layer
    void func_02075db0(void*, int, int);

    // play jingle
    void func_0209c830(void*, int);
    // get jingle status?
    bool func_0209ca2c(void*);

    // send 4x3 matrix multiplication to fifo
    void func_020c51a4(void*);

    int* func_ov017_021a193c(void*);
}

void EquipmentMenu::CornerCursor::Reset()
{
    graphics_ = NULL;
    unknown_4_ = MAKEFIX32(8);
    unknown_8_ = unknown_c_ = 0;
    unknown_10_ = unknown_14_ = 0;
    targetX_ = targetY_ = 0;
    targetWidth_ = targetHeight_ = 0;
    currentX_ = currentY_ = 0;
    currentWidth_ = currentHeight_ = 0;
    drawZ_ = 0;
}

void EquipmentMenu::CornerCursor::Update(int numTicks)
{
    if (numTicks == 0)
        numTicks = 1;

    fix32_t rate = numTicks * MAKEFIX32(0.7f);
    fix32_t threshold = numTicks * MAKEFIX32(0.8f);

    UpdateChannel(&targetX_, &currentX_, rate, threshold);
    UpdateChannel(&targetY_, &currentY_, rate, threshold);
    UpdateChannel(&targetWidth_, &currentWidth_, rate, threshold);
    UpdateChannel(&targetHeight_, &currentHeight_, rate, threshold);
}

static inline fix32_t fix32Floor(fix32_t x)
{
    return x & 0xfffff000;
}

void EquipmentMenu::CornerCursor::Draw(int mode, unsigned short tint)
{
    if (graphics_ == NULL)
        return;

    fix32_t x = currentX_, y = currentY_;

    fix32_t left = fix32Floor(x);
    fix32_t top = fix32Floor(y);
    fix32_t right = fix32Floor(x + currentWidth_ - unknown_4_);
    fix32_t bottom = fix32Floor(y + currentHeight_ - unknown_4_);

    Vector2fix bounds[4] = {
        { left, top },
        { right, top },
        { left, bottom },
        { right, bottom }
    };

    for (int i = 0; i < 4; i++)
    {
        fix32_t drawX = bounds[i].x;
        fix32_t drawY = bounds[i].y;
        switch (mode)
        {
        case 0:
        {
            GXFIFO_MATRIX_PUSH = 0;
            GXFifoWriteTranslate(drawX, drawY, drawZ_);
            ((SPRSprite*)graphics_)[i].tint_ = tint;
            ((SPRSprite*)graphics_)[i].DrawTextureScaleTranslate(0, true);
            GXFIFO_MATRIX_POP = 1;
            break;
        }
        case 1:
        {
            func_02075db0((char*)graphics_ + 0x70 * i, drawX >> 12, drawY >> 12);
            break;
        }
        case 2:
        {
            OBJSpriteSet::Metatile* tiles = (OBJSpriteSet::Metatile*)graphics_;
            tiles[i].position.x = drawX;
            tiles[i].position.y = drawY;
            break;
        }
        }
    }
}

void EquipmentMenu::CornerCursor::UpdateChannel(fix32_t* target, fix32_t* current, fix32_t rate, fix32_t threshold)
{
    fix32_t delta = *target - *current;
    if (fix32abs(delta) >= threshold)
    {
        delta = FIX32_MULTIPLY(delta, rate);
        *current += delta;
    }
    else
        *current = *target;
}

void EquipmentMenu::DrawOverviewBoxes()
{
    GameState* gs = GameState::GetInstance();
    int memberID = func_ov017_021a193c(GetGameResources()->unknown_ptr_3708)[0x13f]; // +4fc
    PartyMember* member = (PartyMember*)gs->GetObject100(memberID);
    const CharacterCustomizationData* customization = func_02052e14(member);

    if (unknown_3db8_)
        return;

    for (int i = 0; i < 8; i++)
    {
        bool shouldHighlight = false;
        if (i == maybeCurrentTab_3dbc_)
            shouldHighlight = true;
        int boxSpriteBase = shouldHighlight * 11;
        int drawY = 24 * i;
        GXFIFO_MATRIX_PUSH = 0;
        GXFIFO_MATRIX_TRANSLATE = MAKEFIX32(127);
        GXFIFO_MATRIX_TRANSLATE = MAKEFIX32(drawY);
        GXFIFO_MATRIX_TRANSLATE = MAKEFIX32(-512);
        spriteArray_1a70_[boxSpriteBase + 4].DrawTextureScaleTranslate(0, true);
        GXFIFO_MATRIX_POP = 1;

        // draw right edge (by rotating left edge piece)
        GXFIFO_MATRIX_PUSH = 0;
        GXFIFO_MATRIX_TRANSLATE = MAKEFIX32(256);
        GXFIFO_MATRIX_TRANSLATE = MAKEFIX32(drawY);
        GXFIFO_MATRIX_TRANSLATE = MAKEFIX32(-512);
        Matrix4x3 rotMatrix = RotationMatrixY(FIX_PI);
        func_020c51a4(&rotMatrix);
        spriteArray_1a70_[boxSpriteBase + 4].DrawTextureScaleTranslate(0, true);
        GXFIFO_MATRIX_POP = 1;
        
        // draw middle rectangle
        GXFIFO_MATRIX_PUSH = 0;
        GXFIFO_MATRIX_TRANSLATE = MAKEFIX32(112);
        GXFIFO_MATRIX_TRANSLATE = MAKEFIX32(drawY);
        GXFIFO_MATRIX_TRANSLATE = MAKEFIX32(-512);
        GXFIFO_MATRIX_SCALE = MAKEFIX32(20);
        GXFIFO_MATRIX_SCALE = MAKEFIX32(1);
        GXFIFO_MATRIX_SCALE = MAKEFIX32(1);
        spriteArray_1a70_[boxSpriteBase + 5].DrawTextureScaleTranslate(0, true);
        GXFIFO_MATRIX_POP = 1;

        // draw the small square background for the icon
        SPRSprite* maybeIconField = &spriteArray_1a70_[boxSpriteBase + 7 + i];
        if (customization->modelIDs[data_ov005_0215cc1c[i]] > 0)
            maybeIconField = &spriteArray_1a70_[boxSpriteBase + 6];
        GXFIFO_MATRIX_PUSH = 0;
        GXFIFO_MATRIX_TRANSLATE = MAKEFIX32(133);
        GXFIFO_MATRIX_TRANSLATE = MAKEFIX32(drawY);
        GXFIFO_MATRIX_TRANSLATE = MAKEFIX32(-511);
        maybeIconField->DrawTextureScaleTranslate(0, true);
        GXFIFO_MATRIX_POP = 1;
    }
}

void EquipmentMenu::DrawSortingMethodText()
{
    if (!(flags_3dcc_ & 0x800))
        return;

    if (unknown_3db8_ == 0 || unknown_3db8_ == 1)
    {
        bgLayer_e84_.BlitSpriteByIndex(0, 22, 22, 22, 22, 10, 2, 0xffff);
    }
    else
    {
        unsigned char spriteIndex = 5;
        if (sortingMethods_3dd4_[maybeCurrentTab_3dbc_] == 1)
            spriteIndex = 4;
        else if (sortingMethods_3dd4_[maybeCurrentTab_3dbc_] == 2)
            spriteIndex = 2;
        else if (sortingMethods_3dd4_[maybeCurrentTab_3dbc_] == 3)
            spriteIndex = 3;
        bgLayer_e84_.BlitSpriteByIndex(spriteIndex, 0, 0, 22, 22, 10, 2, 0xffff);
    }

    bgLayer_e84_.CleanCacheAndUploadIndexBuffer(NULL);
    flags_3dcc_ &= ~0x800;
}

void EquipmentMenu::DrawGridMenuBackground()
{
    if (!(flags_3dcc_ & 0x100))
        return;
    bgLayer_ea4_.PrepareIndexBuffer(NULL);
    bgLayer_ea4_.BlitSpriteByIndex(0, 0, 0, 16, 0, 16, 22, 0xffff);
    unsigned char currentTab = maybeCurrentTab_3dbc_;
    bgLayer_ea4_.BlitSpriteByIndex(currentTab + 1, 0, 0, currentTab * 2 + 15, 0, 4, 3, 0xffff);
    bgLayer_ea4_.CleanIndexBufferCache(NULL);
}

bool EquipmentMenu::ProcessCurseJingle()
{
    if (!(flags_3dcc_ & 0x10000))
        return false;
    
    unsigned char status = curseJingleStatus_3df3_;

    if (status == 0)
    {
        func_0209c830(data_02109bf4, 61);
        curseJingleStatus_3df3_++;
    }
    if (status == 1)
    {
        if (func_0209ca2c(data_02109bf4))
            return true;

        flags_3dcc_ &= ~0x10000;
        curseJingleStatus_3df3_ = 0;
        return false;
    }
    return true;
}