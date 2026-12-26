#include "GameState/EquipmentBag.h"
#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

#ifdef jpn
#define data_020e89fc data_020e8b10
#define data_020e8a04 data_020e8b18
#define data_020e8a14 data_020e8b28
#define data_020e8a24 data_020e8b38
#define data_020e8a34 data_020e8b48

#define func_02054000 func_02055378
#endif

extern const unsigned char data_020e89fc[8];
extern const short data_020e8a04[8];
extern const short data_020e8a14[8];
extern const short data_020e8a24[8];
extern const short data_020e8a34[12];

extern "C"
{
    EquippedWeaponData* func_02054000(PartyMember*);
}

void EquipmentBag::Reset()
{
    pIDArrays_[0] = weaponIDs_;
    pIDArrays_[1] = shieldIDs_;
    pIDArrays_[2] = torsoIDs_;
    pIDArrays_[3] = legIDs_;
    pIDArrays_[4] = headIDs_;
    pIDArrays_[5] = armIDs_;
    pIDArrays_[6] = footIDs_;
    pIDArrays_[7] = accessoryIDs_;

    pCountArrays_[0] = weaponCounts_;
    pCountArrays_[1] = shieldCounts_;
    pCountArrays_[2] = torsoCounts_;
    pCountArrays_[3] = legCounts_;
    pCountArrays_[4] = headCounts_;
    pCountArrays_[5] = armCounts_;
    pCountArrays_[6] = footCounts_;
    pCountArrays_[7] = accessoryCounts_;

    for (int i = 0; i < 8; i++)
    {
        capacities_[i] = data_020e8a24[i];
        bagIndices_[i] = i;
    }

    for (int i = 0; i < 8; i++)
    {
        short* pIDs = pIDArrays_[i];
        char* pCounts = pCountArrays_[i];
        short capacity = capacities_[i];
        for (int j = 0; j < capacity; j++)
        {
            pIDs[j] = -1;
            pCounts[j] = 0;
        }
        unknownField_c28_[i] = 0;
    }
}

bool EquipmentBag::AddItems(short id, char count, int bag)
{
    if (count <= 0)
        return false;

    short existingPosition = FindItem(id, bag);
    if (existingPosition == -2)
        return false;

    int bagSlot = -1;
    for (int i = 0; i < 8; i++)
    {
        if (bagIndices_[i] == bag)
        {
            bagSlot = i;
            break;
        }
    }

    if (bagSlot < 0)
        return false;

    bool success = false;
    char* pCounts = pCountArrays_[bagSlot];
    if (existingPosition >= 0)
    {
        success = true;
        pCounts[existingPosition] += count;
        if (pCounts[existingPosition] > 99)
            pCounts[existingPosition] = 99;
    }
    else
    {
        short* pIDs = pIDArrays_[bagSlot];
        short capacity = capacities_[bagSlot];
        for (short i = 0; i < capacity; i++)
        {
            if (pIDs[i] >= 0)
                continue;

            success = true;
            pIDs[i] = id;
            pCounts[i] = count;
            if (pCounts[i] > 99)
                pCounts[i] = 99;
            break;
        }
    }
    return success;
}

bool EquipmentBag::RemoveItems(short id, char count, int bag)
{
    if (count <= 0)
        return false;

    short existingPosition = FindItem(id, bag);
    if (existingPosition < 0)
        return false;

    int bagSlot;
    for (int i = 0; i < 8; i++)
    {
        if (bagIndices_[i] == bag)
        {
            bagSlot = i;
            break;
        }
    }

    char* pCounts = pCountArrays_[bagSlot];
    pCounts[existingPosition] -= count;
    if (pCounts[existingPosition] <= 0)
    {
        pIDArrays_[bagSlot][existingPosition] = -1;
        pCounts[existingPosition] = 0;
    }
    return true;
}

bool EquipmentBag::CompressSpace(int bag)
{
    int bagSlot = -1;
    for (int i = 0; i < 8; i++)
    {
        if (bagIndices_[i] == bag)
        {
            bagSlot = i;
            break;
        }
    }
    if (bagSlot == -1)
        return false;

    short* pIDs = pIDArrays_[bagSlot];
    char* pCounts = pCountArrays_[bagSlot];
    short capacity = capacities_[bagSlot];

    int lastEmptySpace = 0;
    for (int i = 0; i < capacity; i++)
    {
        if (lastEmptySpace == i)
        {
            if (pIDs[i] < 0)
                lastEmptySpace = i;
            else
                lastEmptySpace++;
        }
        else if (lastEmptySpace != i && pIDs[i] >= 0)
        {
            pIDs[lastEmptySpace] = pIDs[i];
            pCounts[lastEmptySpace] = pCounts[i];
            pIDs[i] = -1;
            pCounts[i] = 0;

            while (pIDs[++lastEmptySpace] >= 0) {}
        }
    }

    return true;
}

short* EquipmentBag::GetIDArray(unsigned int n)
{
    if (n > 7)
        return NULL;
    return pIDArrays_[n];
}

char* EquipmentBag::GetCountArray(unsigned int n)
{
    if (n > 7)
        return NULL;
    return pCountArrays_[n];
}

short EquipmentBag::GetBagCapacity(unsigned int n) const
{
    if (n > 7)
        return -1;
    return capacities_[n];
}

short EquipmentBag::GetNumItemsInBag(unsigned int bag) const
{
    const char* pCounts = GetCountArray(bag);
    short capacity = GetBagCapacity(bag);

    short counter = 0;
    for (short i = 0; i < capacity; i++)
    {
        if (pCounts[i] > 0)
            counter++;
    }
    return counter;
}

unsigned char EquipmentBag::GetBagUnknownField(unsigned int n) const
{
    if (n > 7)
        return -1;
    return unknownField_c28_[n];
}

void EquipmentBag::SetBagUnknownField(unsigned int n, unsigned char value)
{
    if (n <= 7)
        unknownField_c28_[n] = value;
}

short EquipmentBag::GetNthItemID(unsigned int bag, unsigned int idx) const
{
    const short* idPtr = GetIDArray(bag);
    if (idPtr == NULL)
        return -1;

    short numFound = 0;
    unsigned int capacity = GetBagCapacity(bag);
    for (int i = 0; i < capacity; idPtr++, i++)
    {
        if (*idPtr <= 0)
            continue;
        if (idx == numFound)
            return *idPtr;
        numFound++;
    }
    
    return -1;
}

char EquipmentBag::GetNthItemCount(unsigned int bag, unsigned int idx) const
{
    const char* countPtr = GetCountArray(bag);
    if (countPtr == NULL)
        return 0;

    short numFound = 0;
    unsigned int capacity = GetBagCapacity(bag);
    for (int i = 0; i < capacity; countPtr++, i++)
    {
        if (*countPtr <= 0)
            continue;
        if (idx == numFound)
            return *countPtr;
        numFound++;
    }
    
    return 0;
}

char EquipmentBag::GetItemCount(short id, unsigned int bag) const
{
    if (id < 0)
        return 0;

    int bagSlot = -1;
    for (int i = 0; i < 8; i++)
    {
        if (bagIndices_[i] == bag)
        {
            bagSlot = i;
            break;
        }
    }

    if (bagSlot < 0)
    {
        for (int loopBag = 0; loopBag < 8; loopBag++)
        {
            short capacity = data_020e8a14[loopBag];
            const short* pIDs = pIDArrays_[loopBag];
            for (int i = 0; i < capacity; i++)
            {
                if (pIDs[i] == id)
                    return pCountArrays_[loopBag][i];
            }
        }
    }
    else
    {
        short capacity = data_020e8a14[bagSlot];
        const short* pIDs = pIDArrays_[bagSlot];
        for (int i = 0; i < capacity; i++)
        {
            if (pIDs[i] == id)
                return pCountArrays_[bagSlot][i];
        }
    }
    return 0;
}

bool EquipmentBag::RemoveItem(short id, unsigned int bag)
{
    if (id < 0)
        return false;

    int bagSlot = -1;
    for (int i = 0; i < 8; i++)
    {
        if (bagIndices_[i] == bag)
        {
            bagSlot = i;
            break;
        }
    }

    if (bagSlot < 0)
    {
        for (int loopBag = 0; loopBag < 8; loopBag++)
        {
            short capacity = data_020e8a04[loopBag];
            short* pIDs = pIDArrays_[loopBag];
            for (int i = 0; i < capacity; i++)
            {
                if (pIDs[i] != id)
                    continue;

                char* pCounts = pCountArrays_[loopBag];
                if (pCounts[i] != 0)
                    pCounts[i]--;
                if (pCounts[i] == 0)
                    pIDs[i] = -1;
                return true;
            }
        }
    }
    else
    {
        CBool success = RemoveItems(id, 1, bagSlot);
        return success;
    }
    return false;
}

bool EquipmentBag::GetAvailableWeapons(int memberID, int type, short* outIDs, short* outNumWritten) const
{
    PartyMember* member = (PartyMember*)GameState::GetInstance()->GetObject100(memberID);
    if (member == NULL)
        return true;

    EquippedWeaponData* weaponData = func_02054000(member);
    short currentWeaponID = -1;
    if (weaponData != NULL && weaponData->unknown_8_4 <= 11)
        currentWeaponID = weaponData->weaponID;

    short numValid = 0;
    short targetTypeBaseID = data_020e8a34[type];

    if (currentWeaponID > 0)
    {
        short currentTypeBaseID = currentWeaponID - (currentWeaponID % 100);
        if (targetTypeBaseID == currentTypeBaseID)
        {
            outIDs[0] = currentWeaponID;
            numValid++;
        }
    }

    const short* pIDs = GetIDArray(0);
    for (short i = 0; i < EQUIPMENTBAG_CAPACITY_WEAPON; i++)
    {
        short candidateID = pIDs[i];
        // don't rewrite the equipped weapon if there are also some in the bag
        if (candidateID == currentWeaponID)
            continue;

        short candidateTypeBaseID = candidateID - (candidateID % 100);
        if (targetTypeBaseID == candidateTypeBaseID)
        {
            outIDs[numValid] = candidateID;
            numValid++;
        }
    }

    *outNumWritten = numValid;
    return false;
}

unsigned char EquipmentBag::TypeIndexToStorageIndex(unsigned int n)
{
    return data_020e89fc[n];
}

short EquipmentBag::FindItem(short id, unsigned int bag) const 
{
    if (id < 0)
        return -2;
    int bagSlot = -1;
    for (int i = 0; i < 8; i++)
    {
        if (bagIndices_[i] == bag)
        {
            bagSlot = i;
            break;
        }
    }

    if (bagSlot == -1)
        return -2;
    
    short* pIDs = pIDArrays_[bagSlot];
    short capacity = capacities_[bagSlot];
    for (short i = 0; i < capacity; i++)
    {
        if (pIDs[i] == id)
            return i;
    }
    return -1;
}

bool EquipmentBag::SetBagItemSlot(int position, unsigned int bag, short id, char count)
{
    if (id < 0)
        return false;
    if (count < 0 || count > 99)
        return false;

    int bagSlot = -1;
    for (int i = 0; i < 8; i++)
    {
        if (bagIndices_[i] == bag)
        {
            bagSlot = i;
            break;
        }
    }
    if (bagSlot == -1)
        return false;

    short capacity = capacities_[bagSlot];
    if (position < 0 || position >= capacity)
        return false;

    short* pIDs = pIDArrays_[bagSlot];
    char* pCounts = pCountArrays_[bagSlot];
    pIDs[position] = id;
    pCounts[position] = count;
    return true;
}