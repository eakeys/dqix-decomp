#pragma once

#include "Combatant.h"

class PartyMemberStats
{
public:
    char unk_0[0x16c];
    /* 0x16c */ unsigned short vocationLevels[13];
    /* 0x186 */ unsigned char revocationCounts[13];
    char unk_193[0x454 - 0x193];
    /* 0x454 */ short inventory_[8]; // 02083960 / 02084268
    char unk_464[0x9c - 0x64];
    /* 0x49c.0 */ unsigned char gender_ : 1; // 0 = m, 1 = f (matches nouns)

public:
    void AddHeldItem(short id);
    bool RemoveHeldItemByPosition(int pos);
    bool RemoveHeldItemByType(short id);
    int GetNumHeldItems() const;
    int GetNumHeldItemsOfType(short id) const;
};

class PartyMember : public Combatant
{
public:
    // i don't know where the difference in bytes comes from. might be in combatant
#if defined(usa)
    char unk_140[0x10];
#elif defined(jpn)
    char unk_140[4];
#endif
    // offset 0x150 from the start
    PartyMemberStats* partyMemberStats_;
};