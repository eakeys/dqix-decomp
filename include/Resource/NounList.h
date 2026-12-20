#pragma once

#include "../Util/Grammar.h"
#include "StringList.h"

#ifdef usa

class NounList
{
public:
    struct TableEntry
    {
        const char* singularName;
        const char* pluralName;
        uint32_t flags;
        unsigned short id;
    };

    typedef int (*Predicate)(const TableEntry*);

};

Noun* GetNounFromListFile(Noun* noun, const char* file, short id, bool isArchive, bool lock, const char* innerFile);

#endif