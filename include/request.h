#ifndef REQUEST_H
#define REQUEST_H

#include "drive.h"

typedef struct {
    int retries;
    int sectors;
    u32 *destination;
    u32 *cursor;
    volatile int mode;
    int words;
    int remaining;
    int deadline;
    DiscCallback sync, ready;
} ReadRequest;

extern volatile ReadRequest gCdRequest;
extern DiscCallback gCdSyncCallback, gCdReadyCallback, gCdDataCallback;
extern volatile u8 *gDriveIndex, *gDrivePort3;
int cdWaitData(int, u8 *);
int cdSendCommand(u8, u8 *, u8 *, int);
int beginCdRead(void);
int retryCdRead(void);
void receiveCdSector(int, u8 *);

#endif
