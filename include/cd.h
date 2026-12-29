#ifndef CD_H
#define CD_H

#include "types.h"

typedef struct DiscPos {
    u8 minute, second, frame, track;
} DiscPos;

typedef void (*DiscCallback)(u8, u8 *);
typedef void (*DmaCallback)(void);

int CdResetDrive(void);
int CdSync(int mode, u8 *result);
int CdReady(int mode, u8 *result);
int CdSetDebug(int level);
char *CdComstr(u8 command);
char *CdIntstr(u8 interrupt);
DiscCallback CdSyncCallback(DiscCallback callback);
DiscCallback setDiscCallback(DiscCallback callback);
DiscCallback CdDataCallback(DiscCallback callback);

int CdControl(u8 command, DiscPos *param, u8 *result);
int CdControlF(u8 command, u8 *param);
int CdControlB(u8 command, u8 *param, u8 *result);
int CdMix(u8 *mix);
int CdGetSector(void *destination, int words);
DmaCallback CdDataSyncCallback(DmaCallback callback);
int CdDataSync(int mode);
int CdReadSync(int mode, u8 *result);
int CdRead(int sectors, u32 destination, int mode);
int CdRead2(int mode);

DiscPos *CdIntToPos(int sector, DiscPos *pos);
int CdPosToInt(DiscPos *pos);

#endif
