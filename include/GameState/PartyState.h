#pragma once

// sizeof >= 0x2c98.
// Initialized by func_0208660c (usa), seems to handle
// party arrangement and inventory, possibly other things
class PartyState
{
public:
    /* 0x0000 */ char unk_0[0xf78];
    /* 0x0f78 */ unsigned char partyObjectIndices_[4];
    /* 0x0f7c */ unsigned char partySize_;
    /* 0x0f7d */ char unk_f7d[0x2c98 - 0xf7d];
};