#include "Resource/StringList.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include <globaldefs.h>
#include <asmhacks.h>

#if defined(jpn)
#define func_02072aa8 func_02073c38
#define func_020da150 func_020dbb58
#endif

extern "C"
{
    void func_02072aa8(void*, void*, int);
    // allocate & copy string
    char* func_020da150(SafeAllocator*, const char*);
}

#if defined(jpn)
void* GetNAT(const char* natFilename, unsigned int* outLength, short unused);
bool CopyAndReplaceFilename(char* dst, const char* src, short unused);
#else
void* GetNAT(const char* natFilename, unsigned int* outLength, short unused, const char* gp2Filename);
bool CopyAndReplaceFilename(char* dst, const char* src, short unused);
#endif

static int IndexPredicate(const StringList::TableEntry* entry)
{
    return entry->index;
}

static int ConvertOffsetsToPointers(NAT<StringList::TableEntry>* nat, StringList::TableEntry* entry)
{
    entry->string = nat->FixStringPointer(entry->string, NULL);
    return true;
}

StringList::StringList()
{
    Reset();
}

void StringList::Reset()
{
    memset(&natData_0_, 0, sizeof(StringListNAT));
    targetIndex_c_ = -1;
    taskID_10_ = -1;
    StopLoad();
}

void StringList::Destroy()
{
    StopLoad();
    Reset();
}

bool StringList::LoadFromFileEXT(SafeAllocator* alloc, const char* filename,
    const char* innerFilename, short fileNumber, short target)
{
    StopLoad();
    Reset();
    allocator_14_ = alloc;
    targetIndex_c_ = target;
    unknown_e_ = 1;
    if (fileNumber >= 0)
    {
        char replacedFilename[64];
        CopyAndReplaceFilename(replacedFilename, filename, fileNumber);
        if (innerFilename != NULL)
        {
            char replacedInnerName[32];
            CopyAndReplaceFilename(replacedInnerName, innerFilename, fileNumber);
            LoadFromFile(replacedFilename, replacedInnerName);
        }
        else
            LoadFromFile(replacedFilename, NULL);
    }
    else
    {
        if (innerFilename != NULL)
            LoadFromFile(filename, innerFilename);
        else
            LoadFromFile(filename, NULL);
    }
}

bool StringList::LoadFromFile(const char* filename, const char* innerFilename)
{
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    switch (unknown_e_)
    {
    case 1:
        if (filename == NULL)
        {
            StopLoad();
            return true;
        }
        taskID_10_ = (innerFilename != NULL) ?
            loader->QueueLoadFileInGP2(filename, innerFilename, NULL) :
            loader->QueueLoadFile(filename, NULL);
        unknown_e_ = 2;
        return LoadFromFile(NULL, NULL);
    case 2:
        if (loader->GetTaskStatus(taskID_10_) == 0)
            return false;
        unknown_e_ = 3;
        return LoadFromFile(NULL, NULL);
    case 3:
    {
        void* fileData = NULL;
        unsigned int fileSize = 0;
        loader->GetLoadedFileByID(taskID_10_, &fileData, &fileSize);
        if (targetIndex_c_ < 0)
        {
            LoadFromMemory(allocator_14_, fileData, fileSize);
        }
        else
        {
            short searchIndex = targetIndex_c_;
            LoadSubsetFromMemory(allocator_14_, fileData, fileSize, &searchIndex, 1);
        }
        StopLoad();
        return true;
    }
    }
    return true;
}

bool StringList::StopLoad()
{
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (taskID_10_ >= 0)
    {
        loader->RemoveTask(taskID_10_);
        taskID_10_ = -1;
    }
    unknown_e_ = 0;
    allocator_14_ = NULL;
    return true;
}

bool StringList::LoadFromMemory(SafeAllocator* alloc, const void* data, unsigned int length)
{
    if (alloc == NULL || data == NULL || length == 0)
        return false;

    if (alloc == NULL || data == NULL) // ...
        return false;

    memcpy(&natData_0_.header_, data, 4);
    int tableSize = natData_0_.GetTableSize();
    int bufferSize = natData_0_.GetStringSectionSize();

    if (tableSize != 0)
        natData_0_.entries_ = (TableEntry*)alloc->Allocate(tableSize);
    else
        natData_0_.entries_ = NULL;

    if (bufferSize != 0)
        natData_0_.stringData_ = (char*)alloc->Allocate(bufferSize);
    else 
        natData_0_.stringData_ = NULL;

    if (natData_0_.entries_ != NULL)
        memcpy(natData_0_.entries_, (const char*)data + 4, tableSize);

    if (natData_0_.stringData_ != NULL)
        memcpy(natData_0_.stringData_, (const char*)data + (natData_0_.GetTableSize() + 4), bufferSize);
    
    // cast ensures the null check isn't optimized out
    Visitor fixPtrs = (Visitor)&ConvertOffsetsToPointers;
    if (fixPtrs != NULL)
        natData_0_.ForEach(fixPtrs);

    natData_0_.MarkInitialized();
    return true;
}

static inline void CopyEntry(StringList::TableEntry* dst, StringList::TableEntry* src)
{
    dst->index = src->index;
    dst->string = src->string;
}

static inline void SwapEntries(StringList::TableEntry* a, StringList::TableEntry* b)
{
    StringList::TableEntry tmp = *a;
    CopyEntry(a, b);
    CopyEntry(b, &tmp);
}

bool StringList::LoadSubsetFromMemory(SafeAllocator* alloc, void* data,
    unsigned int length, const short* validIndices, unsigned short numValidIndices)
{
    if (alloc == NULL || data == NULL || length == 0 || validIndices == NULL || numValidIndices == 0)
        return false;
    memset(&natData_0_, 0, sizeof(StringListNAT));
    
    StringListNAT natCopy;
    bool useless;
    memset(&natCopy, 0, sizeof(StringListNAT));
    natCopy.Prepare(data, &useless, NULL);

    const short* pSearchTarget = validIndices;
    int numMatching = 0;
    TableEntry* writeDst;
    int searchIdx;
    int searchEnd = numValidIndices;
    for (searchIdx = 0; searchIdx < searchEnd; searchIdx++, pSearchTarget++)
    {
        if (natCopy.BinarySearch(*pSearchTarget, &IndexPredicate) != NULL)
            numMatching++;
    }

    natData_0_.entries_ = (TableEntry*)alloc->Allocate(numMatching * sizeof(TableEntry));
    if (natData_0_.entries_ != NULL)
    {
        natData_0_.SetNumEntries(numMatching);
        pSearchTarget = validIndices;
        writeDst = natData_0_.entries_;
        for (searchIdx = 0; searchIdx < searchEnd; searchIdx++, pSearchTarget++)
        {
            const TableEntry* found = natCopy.BinarySearch(*pSearchTarget, &IndexPredicate);
            if (found == NULL)
                continue;
            const char* name = natCopy.FixStringPointer(found->string, NULL);
            writeDst->index = found->index;
            writeDst->string = func_020da150(alloc, name);
            writeDst++;
        }
    }

    // cocktail shaker sort?!
    if (numMatching >= 2 && this != NULL)
    {
        int numEntries = natData_0_.GetNumEntries();
        if (natData_0_.entries_ != NULL && numEntries != 0)
        {
            int fwdIndex;
            int backIndex;
            int upperLimit = numEntries - 1;
            int lowerLimit = 0;
            while (true)
            {
                backIndex = -1;
                TableEntry* sortCursor = natData_0_.entries_ + lowerLimit;
                for (fwdIndex = lowerLimit; fwdIndex < upperLimit; sortCursor++, fwdIndex++)
                {
                    if (sortCursor[0].index > sortCursor[1].index)
                    {
                        TableEntry* otherEntry = sortCursor + 1;
                        backIndex = fwdIndex;
                        SwapEntries(sortCursor, otherEntry);
                    }
                }
                if (backIndex == -1)
                    break;
                upperLimit = backIndex;
                TableEntry* nextEntry;
                TableEntry* currentEntry = natData_0_.entries_ + upperLimit;
                int lastBackSwap = -1;
                while (backIndex > lowerLimit)
                {
                    nextEntry = currentEntry - 1;
                    if (nextEntry->index > currentEntry->index)
                    {
                        lastBackSwap = backIndex;
                        TableEntry temp = *currentEntry;
                        CopyEntry(currentEntry, nextEntry);
                        CopyEntry(nextEntry, &temp);
                    }
                    currentEntry = nextEntry;
                    backIndex--;
                }
                if (lastBackSwap == -1)
                    break;
                lowerLimit = lastBackSwap;
            }
        }
    }

    return true;
}

bool StringList::LoadFromOwnedMemory(void* data, unsigned int length)
{
    if (data == NULL || length == 0)
        return false;
    bool useless;
    natData_0_.Prepare(data, &useless, &ConvertOffsetsToPointers);
    return true;
}

bool StringList::VerifySize(const void* argData, unsigned int predictedLength)
{
    StringListNAT* data = (StringListNAT*)argData;
    if (data == NULL || predictedLength == 0)
        return false;
    unsigned int trueLength = 4 + data->GetNumEntries() * 8 + data->GetStringSectionSize();
    return trueLength == predictedLength;
}

#ifdef jpn
bool StringList::LoadSubsetFromFile(SafeAllocator* alloc, const char* natFilename,
    const short* searchIndices, unsigned short numSearchIndices, short fileNumber, bool requireLock)
{
    if (requireLock)
        BackgroundLoader::AddLockGlobal();
    
    unsigned int natLength;
    void* nat = GetNAT(natFilename, &natLength, fileNumber);
    bool success = LoadSubsetFromMemory(alloc, nat, natLength, searchIndices, numSearchIndices);

    if (requireLock)
        BackgroundLoader::RemoveLockGlobal();
    return success;
}
#endif

bool StringList::UnknownFunction_020e03f0(void* ptr)
{
    if (ptr == NULL)
        return false;
    func_02072aa8(ptr, natData_0_.entries_, GetNumEntries());
    return true;
}

int StringList::GetNumEntries() const
{
    return natData_0_.GetNumEntries();
}

const char* StringListNATGetString(const NAT<StringList::TableEntry>* nat, int idx);

const char* StringList::GetString(int idx) const
{
    return StringListNATGetString(&natData_0_, idx);
}

char* StringList::GetAndCopyString(char* buffer, int idx) const
{
    if (buffer == NULL)
        return NULL;
    const char* src = StringListNATGetString(&natData_0_, idx);
    if (src == NULL)
    {
        *buffer = '\0';
        return NULL;
    }
    strcpy(buffer, src);
    return buffer;
}

const char* StringListNATGetString(const NAT<StringList::TableEntry>* nat, int idx)
{
    if (nat == NULL)
        return NULL;
    const StringList::TableEntry* result = nat->BinarySearch(idx, &IndexPredicate);
    if (result != NULL)
        return result->string;
    return NULL;
}

char* GetStringFromNAT(char* buffer, void* nat, unsigned int natLength, int idx)
{
    if (buffer == NULL || nat == NULL || natLength == 0 || idx < 0)
        return NULL;
    NAT<StringList::TableEntry> natHandle;
    memset(&natHandle, 0, sizeof(NAT<StringList::TableEntry>));
    bool useless;
    natHandle.Prepare(nat, &useless, &ConvertOffsetsToPointers);
    const char* result = StringListNATGetString(&natHandle, idx);
    if (result == NULL)
    {
        *buffer = '\0'; // write out empty string
        return NULL;
    }
    strcpy(buffer, result);
    return buffer;
}

char* GetStringFromNAT(char* buffer, const char* natFilename, int idx,
    short number, bool requireLock
#if !defined(jpn)
    , const char* gp2Filename
#endif
){
    if (buffer == NULL || natFilename == NULL || idx < 0)
        return NULL;
    if (requireLock)
        BackgroundLoader::AddLockGlobal();
    unsigned int natLength;
#if defined(jpn)
    GetNAT(natFilename, &natLength, number);
    char* result = GetStringFromNAT(buffer, g_fileScratchSpace, natLength, idx);
#else
    void* nat = GetNAT(natFilename, &natLength, number, gp2Filename);
    char* result = GetStringFromNAT(buffer, nat, natLength, idx);
#endif
    if (requireLock)
        BackgroundLoader::RemoveLockGlobal();
    return result;
}

void* GetNAT(const char* natFilename, unsigned int* outLength, short number
#ifdef usa
    , const char* gp2Filename
#endif
){
    if (natFilename == NULL)
        return NULL;
    *outLength = 0;
    char replacedNatName[64];
    CopyAndReplaceFilename(replacedNatName, natFilename, number);
#ifdef usa
    if (gp2Filename == NULL)
    {
#endif
        LoadFileIntoMemory(replacedNatName, g_fileScratchSpace, outLength);
        if (*outLength != 0)
            return g_fileScratchSpace;
#ifdef usa
    }
    else
    {
        void* extraction = ExtractFileFromGP2(gp2Filename, replacedNatName, outLength);
        if (extraction != NULL)
            return extraction;
    }
#endif
    return NULL;
}

bool CopyAndReplaceFilename(char* dst, const char* src, short number)
{
    if (dst == NULL || src == NULL)
        return false;
    
    sprintf(dst, src, number);
    char* extension = strstr(dst, ".bin");
    if (extension != NULL)
        strcpy(extension, ".nat");
    return true;
}