#pragma once

#include "InventoryBag.h"

// sizeof >= 0x2c98.
// Initialized by func_0208660c (usa), seems to handle
// party arrangement and inventory, possibly other things
class PartyState
{
public:
    /* 0x0000 */ InventoryBag everydayItems_;
    /* 0x000c */ short everydayItemIDs_[152];
    /* 0x013c */ char everydayItemCounts_[152];

    /* 0x01d4 */ char unk_1d4[0xe04 - 0x1d4];

    /* 0x0e04 */ InventoryBag importantItems_;
    /* 0x0e10 */ short importantItemIDs_[94];
    /* 0x0ecc */ char importantItemCounts_[94];

    /* 0x0f2a */ char unk_f2a[0x78 - 0x2a];
    
    /* 0x0f78 */ unsigned char partyObjectIndices_[4];
    /* 0x0f7c */ unsigned char partySize_;
    /* 0x0f7d */ char unk_f7d[0x2c98 - 0xf7d];
};