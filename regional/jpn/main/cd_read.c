#include "cd.h"

extern int cdSetMix(u8 *mix);
extern int cdFetchSector(void *destination, int words);
extern DmaCallback cdSetInterrupt(int channel, DmaCallback callback);
extern int cdPoll(int mode, u8 *result);
extern int cdStartRead(u32 destination, int sectors, int mode);

int CdMix(u8 *mix) {
    cdSetMix(mix);
    return 1;
}

int CdGetSector(void *destination, int words) {
    return !cdFetchSector(destination, words);
}

DmaCallback CdDataSyncCallback(DmaCallback callback) {
    return cdSetInterrupt(3, callback);
}

int CdDataSync(int mode) {
    extern char gCdDataMessage[];
    extern int bootPrintf(const char *, ...);
    return bootPrintf(gCdDataMessage);
}

int CdReadSync(int mode, u8 *result) {
    return cdPoll(mode, result);
}

int CdRead(int sectors, u32 destination, int mode) {
    int retries = 3;
    for (; retries != -1; retries--) {
        if (cdStartRead(destination, sectors, mode)) {
            continue;
        }
        return 1;
    }
    return 0;
}
