#include "cd.h"

extern void biosFlushCache(void);

int seekDisc(u8 *pos);
int stopDisc(void);
int discStatus(u8 *status);
int readSectors(int sectors, u32 dest, int mode);
int discSuccess(void);

void installDiscCalls(void) {
    volatile u32 *table = (volatile u32 *)0xA0000000;
    biosFlushCache();
    table[0x3E0 / 4] = (u32)seekDisc;
    table[0x3F0 / 4] = (u32)discStatus;
    table[0x3F8 / 4] = (u32)readSectors;
    table[0x414 / 4] = (u32)stopDisc;
    table[0x454 / 4] = (u32)discSuccess;
    table[0x488 / 4] = (u32)discSuccess;
    table[0x48C / 4] = (u32)discSuccess;
}

int seekDisc(u8 *pos) {
    return CdControlB(0x15, pos, 0);
}

int stopDisc(void) {
    return CdControlB(8, 0, 0);
}

int discStatus(u8 *status) {
    u8 result[8];
    int ok = CdControlB(1, 0, result);
    *status = result[0];
    return ok;
}

int readSectors(int sectors, u32 dest, int mode) {
    int result;
    CdRead(sectors, dest, mode);
    while ((result = CdReadSync(1, 0)) > 0) {
    }
    return !result;
}

int discSuccess(void) {
    return 1;
}
