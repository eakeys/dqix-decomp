#pragma once

#include "Combatant.h"

// I don't know how large this struct is, at least 0x1c
struct EquippedWeaponData
{
    char unk_0[4];
    const char* name;
    unsigned int unknown_8_0 : 4;
    unsigned int unknown_8_4 : 5;
    unsigned int unk_8_9 : 23;
    char unk_c[0xc];
    short weaponID;
    char unk_1a[2];
};

class PartyMemberStats
{
public:
    char unk_0[0x16c];
    /* 0x16c */ unsigned short vocationLevels[13];
    /* 0x186 */ unsigned char revocationCounts[13];
    char unk_193[0x294 - 0x193];
    /* 0x294 */ EquippedWeaponData weaponData_;
    char unk_294_plus[0x454 - 0x294 - sizeof(EquippedWeaponData)];
    /* 0x454 */ short inventory_[8];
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