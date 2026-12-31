#include "UI/EquipmentMenu.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Graphics.h"

extern const unsigned char data_ov005_0215cc1c[8];

extern "C"
{
    CharacterCustomizationData* func_02052e14(PartyMember*);

    // send 4x3 matrix multiplication to fifo
    void func_020c51a4(void*);

    int* func_ov017_021a193c(void*);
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
    if (!(bgDirtyFlags_3dcc_ & 0x800))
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
    bgDirtyFlags_3dcc_ &= ~0x800;
}

void EquipmentMenu::DrawGridMenuBackground()
{
    if (!(bgDirtyFlags_3dcc_ & 0x100))
        return;
    bgLayer_ea4_.PrepareIndexBuffer(NULL);
    bgLayer_ea4_.BlitSpriteByIndex(0, 0, 0, 16, 0, 16, 22, 0xffff);
    unsigned char currentTab = maybeCurrentTab_3dbc_;
    bgLayer_ea4_.BlitSpriteByIndex(currentTab + 1, 0, 0, currentTab * 2 + 15, 0, 4, 3, 0xffff);
    bgLayer_ea4_.CleanIndexBufferCache(NULL);
}