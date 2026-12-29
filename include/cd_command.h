#ifndef CD_COMMAND_H
#define CD_COMMAND_H

#include "cd.h"

extern DiscCallback gCdSyncCallback;
extern DiscCallback gCdReadyCallback;
extern int gCdStatus;
extern int gCdUsesLocation[];
int cdWaitCommand(int, u8 *);
int cdSendCommand(u8, u8 *, u8 *, int);
void cdStreamDma(void);
void cdStreamReady(u8, u8 *);
DmaCallback cdSetInterrupt(int, DmaCallback);

/* Suppress the completion callback during preliminary drive commands. */
static inline int control(u8 cmd, u8 *param, u8 *result, int fast) {
    DiscCallback old = gCdSyncCallback;
    int retries = 3;

    do {
        if (cmd != 1) {
            gCdSyncCallback = 0;
            if (gCdStatus & 0x10) {
                cdSendCommand(1, 0, 0, 0);
                continue;
            }
            if (param && gCdUsesLocation[cmd] && cdSendCommand(2, param, result, 0)) {
                continue;
            }
            gCdSyncCallback = old;
        }
        if (!cdSendCommand(cmd, param, result, fast)) {
            return 0;
        }
    } while (retries--);
    gCdSyncCallback = old;
    return -1;
}

#endif
