#pragma once

#include <std_library_functions.h>
#include "../Memory/SafeAllocator.h"

template<class EntryType>
class NAT
{
public:
    typedef int (*Predicate)(const EntryType*);
    typedef int (*Visitor)(NAT<EntryType>*, EntryType*);

    struct Header
    {
        uint32_t numEntries_ : 12;
        uint32_t stringSectionSize_ : 19;
        uint32_t initialized_ : 1;
    };

    Header header_;
    EntryType* entries_;
    char* stringData_;

    int GetNumEntries() const { return header_.numEntries_; }
    int SetNumEntries(int to) { header_.numEntries_ = to; }
    int GetTableSize()
    {
        if (ALWAYS_FALSE())
            return 0;
        int numEntries = header_.numEntries_;
        return numEntries * sizeof(EntryType);
    }
    int GetStringSectionSize() const { return header_.stringSectionSize_; }
    CBool IsInitialized() const { return header_.initialized_; }
    void MarkInitialized() { header_.initialized_ = true; }

    char* FixStringPointer(const char* initial, char* fallback)
    {
        char* ret = fallback;
        bool useFallback = true;
        int offset = initial - (char*)NULL;
        
        if (offset != -1 && stringData_ != NULL)
            useFallback = false;

        if (!useFallback)
            ret = stringData_ + offset;
        return ret;
    }

    bool ForEach(Visitor proc)
    {
        if (entries_ == NULL || GetNumEntries() == 0 || proc == NULL)
        return false;
        int numEntries = GetNumEntries();
        EntryType* loopEntry = entries_;
        for (int i = 0; i < numEntries; i++, loopEntry++)
        {
            proc(this, loopEntry);
        }
        return true;
    }
    // set up tableData and stringData pointers to point into the
    // specified data (without making a copy).
    // writes the initialized bit to the provided data - definitely not const!
    bool Prepare(void* data, bool* useless, Visitor visitor)
    {
        *useless = false;
        if (data == NULL)
            return false;
        memcpy(&header_, data, 4);
        entries_ = (EntryType*)((char*)data + 4);
        int stringOffset = GetTableSize() + 4;
        stringData_ = (char*)data + stringOffset;
        if (IsInitialized())
        {
            *useless = true;
            return true;
        }
        ForEach(visitor);
        MarkInitialized();
        ((NAT<EntryType>*)data)->MarkInitialized();
        return true;
    }

    const EntryType* BinarySearch(int target, Predicate pred) const
    {
        EntryType* entries = entries_;

        if (entries == NULL || pred == NULL)
            return NULL;
        if (GetNumEntries() == 0)
            return NULL;
        
        int searchMin = 0;
        int searchMax = GetNumEntries() - 1;
        while (searchMin <= searchMax)
        {
            int candidateIndex = searchMin + ((searchMax - searchMin + 1) >> 1);
            EntryType* candidateEntry = &entries[candidateIndex];
            int outcome = pred(candidateEntry);
            if (outcome == target)
                return candidateEntry;
            else if (outcome > target)
                searchMax = candidateIndex - 1;
            else
                searchMin = candidateIndex + 1;
        }

        return NULL;
    }
};

// sizeof == 0x18
// instances exist at 02153694, 021536ac (usa)
// stores a list of strings for a particular purpose, e.g. menu strings
// or yes/no etc
class StringList
{
public:
    struct TableEntry
    {
        short index;
        const char* string;
    };

    typedef NAT<TableEntry> StringListNAT;

    typedef int (*Predicate)(const TableEntry*);
    typedef int (*Visitor)(StringListNAT*, TableEntry*);
    
    NAT<TableEntry> natData_0_;
    short targetIndex_c_;
    short unknown_e_;
    int taskID_10_;
    SafeAllocator* allocator_14_;    

public:
    StringList();

    void Reset();
    void Destroy();

    bool LoadFromFileEXT(SafeAllocator* alloc, const char* filename, const char* innerFilename,
        short fileNumber, short target);
    // to load from a gp2, pass (gp2, file in gp2)
    // to load directly from a nat, pass (nat, NULL)
    bool LoadFromFile(const char* filename, const char* innerFilename);
    bool StopLoad();

    bool LoadFromMemory(SafeAllocator* alloc, const void* data, unsigned int length);

    // only loads the strings whose ID is in the specified subset
    bool LoadSubsetFromMemory(SafeAllocator* alloc, void* data, unsigned int length,
        const short* subset, unsigned short subsetSize);

    bool LoadFromOwnedMemory(void* data, unsigned int length);
    bool VerifySize(const void* data, unsigned int predictedLength);
    
    // jpn exclusive
    // only loads the strings whose ID is in the specified subset
    bool LoadSubsetFromFile(SafeAllocator* alloc, const char* natFilename, const short* subset,
        unsigned short subsetSize, short fileNumber, bool requireLock);

    // no idea what this does, only called in one place
    bool UnknownFunction_020e03f0(void* ptr);

    // usa/eur-exclusive
    int GetNumEntries() const;
    const char* GetString(int idx) const;
    // jpn-exclusive
    char* GetAndCopyString(char* buffer, int idx) const;
    
};

char* GetStringFromNAT(char* buffer, void* nat, unsigned int natLength, int idx);

#if defined(jpn)

char* GetStringFromNAT(char* buffer, const char* natFilename, int idx,
    short fileNumber, bool requireLock);

#elif defined(usa)

// fileNumber: in theory, you can put a single %d in the filename (nat / gp2 / both)
// and it will be replaced by this. In practice it doesn't ever seem to be used
char* GetStringFromNAT(char* buffer, const char* natFilename, int idx,
    short fileNumber, bool requireLock, const char* gp2Filename);

#endif