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
        if (i == unknown_3dbc_)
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