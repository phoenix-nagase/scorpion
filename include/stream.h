#ifndef STREAM_H
#define STREAM_H

#include "cd.h"

typedef union {
    u32 words[8];
    s16 fields[16];
} RingEntry;

/* FAKE(expr): force the status access through a volatile pointer so
 * the compiler reloads the ring base and indices across status changes. */
#define STREAM_STATUS(entry) (*(volatile u16 *)(entry))
#define STREAM_CONTROL(entry) (*(volatile u32 *)(entry))

extern RingEntry *gStreamRing;
extern int gStreamCount, gStreamReadIndex, gStreamWriteIndex, gStreamNextIndex;
extern int gStreamBusy, gStreamPending;
extern volatile u8 *gCdIndexPort, *gCdRequestPort;
extern DmaCallback gStreamCallback;

void clearStreamEntries(int index, u32 count);
void setStreamRing(RingEntry *entries, int count);
void stopStreamRing(void);
void setStreamMode(int, int, int, DmaCallback, DmaCallback);
int releaseStreamFrame(u32 *data);
int getStreamFrame(u32 **data, RingEntry **header);

#endif
