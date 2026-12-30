#include "GameState/PartyMember.h"

extern "C"
{
#ifdef jpn
    int func_020d4a54(const char*); // string length
#endif
}

char* PartyMemberStats::GetEquippedItemName(int slot)
{
#if defined(usa)
    char* lookup[] =
    {
        /* 0 */ torsoArmorName_,
        /* 1 */ legArmorName_,
        /*2-4*/ blankStringBuffer_, blankStringBuffer_, blankStringBuffer_,
        /* 5 */ armArmorName_,
        /* 6 */ footArmorName_,
        /* 7 */ headArmorName_,
        /* 8 */ weaponName_,
        /* 9 */ shieldName_,
        /*10 */ accessoryName_
    };
    return lookup[slot];
#elif defined(jpn)
    return equippedItemNames_[slot];
#endif
}

void PartyMemberStats::PrepareItemDataPointers()
{
    for (int i = 0; i < 11; i++)
    {
        equippedItemData_[i].Reset();
        equippedItemData_[i].name = GetEquippedItemName(i);
        equippedItemData_[i].extra = &extendedItemData_[i];
    }
}

ItemData* PartyMemberStats::GetEquippedItemByID(short id)
{
    for (int i = 0; i < 11; i++)
    {
        if (equippedItemData_[i].itemID == id)
            return &equippedItemData_[i];
    }
    return NULL;
}

void PartyMemberStats::SetEquippedItem(const ItemData* item, int slotFallback)
{
    if (item == NULL)
        return;
    int storageIndex = -1;
    switch (item->itemType)
    {
    case 0:
        storageIndex = 8;
        break;
    case 1:
        storageIndex = 9;
        break;
    case 4:
        storageIndex = 7;
        break;
    case 2:
        storageIndex = 0;
        break;
    case 5:
        storageIndex = 5;
        break;
    case 3:
        storageIndex = 1;
        break;
    case 6:
        storageIndex = 6;
        break;
    case 7:
        storageIndex = 10;
        break;
    case 11:
        storageIndex = slotFallback;
        break;
    }
    if (storageIndex < 0)
        return;
    ItemData* target = &equippedItemData_[storageIndex];
    ItemDataExtended* extTarget = target->extra;
    char* targetName = target->name;
    ItemDataExtended* extSource = item->extra;
    *extTarget = *extSource;
    
#if defined(usa)
    *targetName = 0;
    if (item->name != NULL)
    {
        memset(targetName, 0, 0x30);
        sprintf(targetName, item->name);
    }
#elif defined(jpn)
    memset(targetName, 0, 0x14);
    if (item->name != NULL)
        memcpy(targetName, item->name, func_020d4a54(item->name));
#endif
    target->Reset();
    *target = *item;
    target->extra = &extendedItemData_[storageIndex];
    target->name = GetEquippedItemName(storageIndex);
}

void PartyMemberStats::RemoveEquippedItem(int slot)
{
    ItemData* itemDataArray;
    int itemDataSlot = -1;
    int modelIDSlot = -1;
    switch (slot)
    {
    case 0:
        itemDataSlot = 8;
        modelIDSlot = 7;
        break;
    case 1:
        itemDataSlot = 9;
        modelIDSlot = 8;
        break;
    case 4:
        itemDataSlot = 7;
        modelIDSlot = 6;
        break;
    case 2:
        itemDataSlot = 0;
        modelIDSlot = 0;
        break;
    case 5:
        itemDataSlot = 5;
        modelIDSlot = 4;
        break;
    case 3:
        itemDataSlot = 1;
        modelIDSlot = 1;
        break;
    case 6:
        itemDataSlot = 6;
        modelIDSlot = 5;
        break;
    case 7:
        itemDataSlot = 10;
        modelIDSlot = 9;
        break;
    }
    if (itemDataSlot < 0 || modelIDSlot < 0)
        return;

    itemDataArray = equippedItemData_;

    ItemData* mainData = &itemDataArray[itemDataSlot];
    ItemDataExtended* extData = mainData->extra;
    char* itemName = mainData->name;
    customization_.modelIDs[modelIDSlot] = -1;
    memset(extData, 0, sizeof(ItemDataExtended));
#if defined(usa)
    itemName[0] = 0;
#elif defined(jpn)
    memset(itemName, 0, 0x14);
#endif
    mainData->Reset();
    itemDataArray[itemDataSlot].extra = &extendedItemData_[itemDataSlot];
    mainData->name = GetEquippedItemName(itemDataSlot);
}


void PartyMemberStats::AddHeldItem(short id)
{
    if (id < 0)
        return;

    for (int i = 0; i < 8; i++)
    {
        if (inventory_[i] >= 0)
            continue;
        
        inventory_[i] = id;
        return;
    }
}

bool PartyMemberStats::RemoveHeldItemByPosition(int pos)
{
    if (pos < 0 || pos >= 8)
        return;

    inventory_[pos] = -1;

    for (int i = pos; i < 7; i++)
    {
        inventory_[i] = inventory_[i + 1];
        inventory_[i + 1] = -1;
    }
}

bool PartyMemberStats::RemoveHeldItemByType(short id)
{
    if (id < 0)
        return false;

    bool itemFound = false;
    for (int i = 0; i < 8; i++)
    {
        if (id != inventory_[i])
            continue;
        
        inventory_[i] = -1;
        itemFound = true;
        break;
    }

    if (itemFound)
    {
        for (int i = 0; i < 7; i++)
        {
            if (inventory_[i] < 0)
            {
                inventory_[i] = inventory_[i + 1];
                inventory_[i + 1] = -1;
            }
        }
    }

    return itemFound;
}

int PartyMemberStats::GetNumHeldItems() const
{
    int counter = 0;
    for (int i = 0; i < 8; i++)
    {
        if (inventory_[i] > 0)
            counter++;
    }
    return counter;
}

int PartyMemberStats::GetNumHeldItemsOfType(short id) const
{
    if (id < 0)
        return 0;
    int counter = 0;
    for (int i = 0; i < 8; i++)
    {
        short loopItem = inventory_[i];
        if (loopItem < 0)
            break;
        if (loopItem == id)
            counter++;
    }
    return counter;
}

// another use of it comes later on in this TU but this matches things for now
void hack_to_emit_itemdata_copy_assignment() { ItemData a, b; a = b; }