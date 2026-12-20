#ifdef usa

#include "Resource/NounList.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"

bool ReplaceBinFilename(char* output, const char* input, bool);
const void* GetFileOrArchiveFile(const char* file, unsigned int* pOutLength, bool unknown, const char* archiveName);
Noun* PopulateNoun(Noun* into, const void* file, unsigned int fileLength, short id);

int GetNounListEntryID(const NounList::TableEntry* entry)
{
    return entry->id;
}

Noun* PopulateNoun(Noun* into, const void* file, unsigned int fileLength, short id)
{
    
}

Noun* GetNounFromListFile(Noun* noun, const char* file, short id, bool unknown, bool lock, const char* archiveName)
{
    if (noun == NULL || file == NULL || id < 0)
        return NULL;
    if (lock)
        BackgroundLoader::AddLockGlobal();

    unsigned int fileLength;
    const void* fileData = GetFileOrArchiveFile(file, &fileLength, unknown, archiveName);
    Noun* ret = PopulateNoun(noun, fileData, fileLength, id);

    if (lock)
        BackgroundLoader::RemoveLockGlobal();
    return ret;
}

const void* GetFileOrArchiveFile(const char* filename, unsigned int* pOutLength, bool unknown, const char* archiveName)
{
    if (filename == NULL)
        return NULL;

    *pOutLength = 0;
    char replacedFilename[64];
    ReplaceBinFilename(replacedFilename, filename, unknown);

    if (archiveName == NULL)
    {
        const void* data = LoadFileIntoMemory(replacedFilename, g_fileScratchSpace, pOutLength);
        if (*pOutLength != 0)
            return g_fileScratchSpace;
    }
    else
    {
        const void* data = ExtractFileFromGP2(archiveName, replacedFilename, pOutLength);
        if (data != NULL)
            return data;
    }

    return NULL;
}

bool ReplaceBinFilename(char* output, const char* input, bool)
{
    if (output == NULL || input == NULL)
        return false;

    sprintf(output, input);
    char* extension = strstr(output, ".bin");
    if (extension != NULL)
        strcpy(extension, ".nat");
    return true;
}

#endif