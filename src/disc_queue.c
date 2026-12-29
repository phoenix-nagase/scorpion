#include "common.h"
#include "boot.h"

/* FAKE(expr): prefix updates reload both counters in retail */
volatile u32 gRequestCount = 0, gRequestIndex = 0;
int gReadResult = 0;
u32 gReadState = 0, gErrorCountdown = 0, gRetryRead = 0;
u32 gReadUnknown;

void prepareDiscQueue(void) {
    u32 i;

    for (i = 0; i < gRequestCount; i++) {
        gDiscQueue[i] = findFileEntry(gRequestIds[i]);
    }
    if (gRequestCount > 1) {
        sortFileEntries(gDiscQueue, 0, gRequestCount - 1, compareFilePositions);
    }
}

int seekQueuedFile(void) {
    return CdControl(2, &gDiscQueue[gRequestIndex]->pos, 0);
}

int readQueuedFile(void) {
    /* FAKE(expr): retain the halfword mask before the sector count is passed to CdRead */
    return CdRead(((volatile FileEntry *)gDiscQueue[gRequestIndex])->sectors,
                  gDiscQueue[gRequestIndex]->value, 0x80);
}

int pollDiscRead(void) {
    return CdReadSync(1, 0);
}

void updateDiscQueue(void) {
    int i; /* FAKE(pad): preserve retail stack frame */
    gFileIndex = (FileEntry *)((u8 *)gBootState + 0x1F4);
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
            } else {
                gReadState = 1;
            }
            gReadUnknown = 0;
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
