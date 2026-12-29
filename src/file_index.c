#include "common.h"
#include "boot.h"

void buildFileIndex(BootFile *file, u32 count) {
    u32 i;
    DiscFile info;
    FileEntry *entry;

    gFileIndex = (FileEntry *)((u8 *)gBootState + 0x1F4);
    entry = gFileIndex;
    for (i = 0; i < count; i++, file++, entry++) {
        if (!CdSearchFile(&info, file->path)) {
            bootPrintf(fileNotFoundFormat, file->path);
            biosExit(-1);
        }
        entry->index = i;
        entry->value = file->value;
        entry->type = file->type;
        entry->sectors = (info.size + 2047) >> 11;
        entry->pos.minute = info.pos.minute;
        entry->pos.second = info.pos.second;
        entry->pos.frame = info.pos.frame;
    }
}

FileEntry *findFileEntry(u16 index) {
    FileEntry *entry = gFileIndex;

    while (entry->index != index) {
        entry++;
    }
    return entry;
}

int compareFilePositions(FileEntry *a, FileEntry *b) {
    int first = CdPosToInt(&a->pos);
    int second = CdPosToInt(&b->pos);

    return first - second;
}
