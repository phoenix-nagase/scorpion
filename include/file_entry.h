#ifndef FILE_ENTRY_H
#define FILE_ENTRY_H

#include "cd.h"

typedef struct FileEntry {
    u16 index;
    u16 unk2;
    u8 type;
    u16 sectors;
    u32 value;
    DiscPos pos;
} FileEntry;

#endif
