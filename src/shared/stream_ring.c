#include "stream.h"

void EnterCriticalSection(void);
void ExitCriticalSection(void);

void setStreamRing(RingEntry *entries, int count) {
    gStreamRing = entries;
    gStreamCount = count;
    gStreamNextIndex = gStreamWriteIndex = gStreamReadIndex = 0;
    gStreamBusy = 0;
    clearStreamEntries(0, count);
    gStreamPending = 0;
}

void resetStreamRing(void) {
    gStreamNextIndex = gStreamWriteIndex = gStreamReadIndex = 0;
    gStreamBusy = 0;
    clearStreamEntries(0, gStreamCount);
    gStreamPending = 0;
}

void stopStreamRing(void) {
    EnterCriticalSection();
    CdDataSyncCallback(0);
    setDiscCallback(0);
    *gCdIndexPort = 0;
    *gCdRequestPort = 0;
    ExitCriticalSection();
}
