#include "boot.h"

FileEntry *gFileIndex;
volatile u32 gRequestCount;

extern u8 *gLoaderState;
volatile u32 gRequestIndex;
int gReadResult;
u32 gReadState, gErrorCountdown, gRetryRead;
unsigned gLoaderProcessIndex, gLoaderProcessState;
extern int (*gFileHandlers[])(u32);

void prepareDiscQueue(void);
int seekQueuedFile(void);
int readQueuedFile(void);
int pollDiscRead(void);
void sortLoaderEntries(FileEntry **, int, int, int (*)(FileEntry *, FileEntry *));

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

void prepareDiscQueue(void) {
    u32 i;

    for (i = 0; i < gRequestCount; i++) {
        gDiscQueue[i] = findFileEntry(gRequestIds[i]);
    }
    if (gRequestCount > 1) {
        sortLoaderEntries(gDiscQueue, 0, gRequestCount - 1, compareFilePositions);
    }
}

int seekQueuedFile(void) {
    return CdControl(2, &gDiscQueue[gRequestIndex]->pos, 0);
}

int readQueuedFile(void) {
    int sectors = gDiscQueue[gRequestIndex]->sectors;
    /* FAKE(asm): retain the second volatile index lookup after the sector load. */
    __asm__("" : : "r"(sectors));
    return CdRead(sectors,
                  gDiscQueue[gRequestIndex]->value, 0x80);
}

int pollDiscRead(void) {
    return CdReadSync(1, 0);
}

void updateDiscQueue(void) {
    if (gErrorCountdown) {
        gErrorCountdown--;
    }
    if (!gErrorCountdown && CdSync(1, 0) == 5) {
        gReadState = 0;
        gRetryRead = 1;
        gErrorCountdown = 240;
        bootPrintf(discErrorMessage);
        return;
    }
    gFileIndex = (FileEntry *)((u8 *)gLoaderState + 0x1F4);
    if (gRequestCount) {
        if (CdSync(1, 0) != 2 && gRequestCount != 3 && !gRetryRead) {
            return;
        }
        switch (gReadState) {
        case 0:
            gRetryRead = 0;
            gRequestIndex = 0;
            prepareDiscQueue();
            gReadState++;
            break;
        case 1:
            if (!seekQueuedFile()) {
                break;
            } else {
                gReadState++;
            }
        case 2:
            if (readQueuedFile()) {
                gReadState++;
            }
            break;
        case 3:
            gReadResult = pollDiscRead();
            if (gReadResult == -1) {
                bootPrintf(readErrorMessage);
                gErrorCountdown = 240;
                gReadState = 1;
                break;
            }
            if (!gReadResult) {
                if (!--gRequestCount) {
                    gReadState = 0;
                } else {
                    gReadState = 1;
                }
                ++gRequestIndex;
                break;
            }
        }
    }
}

int processLoaderFiles(unsigned count) {
    FileEntry *entry;
    switch (gLoaderProcessState) {
    case 0:
        if (gLoaderProcessIndex < count) {
            entry = findFileEntry(gRequestIds[gLoaderProcessIndex]);
            gLoaderProcessIndex += gFileHandlers[entry->type](entry->value);
        } else {
            gLoaderProcessState = 1;
        }
        return 0;
    case 1:
        gLoaderProcessIndex = 0;
        gLoaderProcessState = 0;
        return 1;
    }
}

void readProgramHeaders(Program *programs) {
    u32 i, j;
    u32 buffer[514];
    u32 state;
    int reading;
    u32 *dest;
    FileEntry *entry;

    for (i = 0; i < gRequestCount; i++) {
        gDiscQueue[i] = findFileEntry(gRequestIds[i]);
    }
    { /* FAKE(block): omit the compiler nop before the loop */
        for (i = 0, gRequestIndex = 0; i < gRequestCount; i++, gRequestIndex++) {
            dest = (u32 *)&programs[i];
            state = 0;
            reading = 1;
            entry = findFileEntry(gRequestIds[gRequestIndex]);
            while (reading) {
                switch (state) {
                case 0:
                    { /* FAKE(block): omit the compiler nop before the loop */
                        while (!seekQueuedFile()) {
                        }
                    }
                    { /* FAKE(block): omit the compiler nop before the loop */
                        while (!CdRead(1, (u32)buffer, 0x80)) {
                        }
                    }
                    if (CdSync(1, 0) == 5) {
                        break;
                    } else {
                        state++;
                    }
                case 1:
                    gReadResult = pollDiscRead();
                    if (gReadResult == -1 || CdSync(1, 0) == 5) {
                        state--;
                    }
                    if (gReadResult == 0) {
                        state++;
                    }
                    break;
                case 2:
                    { /* FAKE(block): omit the compiler nop before the loop */
                        for (j = 0; j < 15; j++) {
                            dest[j] = buffer[j + 4];
                        }
                    }
                    CdIntToPos(CdPosToInt(&entry->pos) + 1, &entry->pos);
                    entry->sectors--;
                    entry->value = buffer[6];
                    reading = 0;
                }
            }
        }
    }
    gRequestCount = 0;
}

void pauseLoaderDisc(void) {
    while (!CdControlB(9, 0, 0)) {}
    setDiscCallback(0);
}
