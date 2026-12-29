#include "cd.h"

#define FROM_BCD(value) (((value) >> 4) * 10 + ((value) & 15))
#define TO_BCD(value) (((value) / 10 << 4) + (value) % 10)

DiscPos *CdIntToPos(int sector, DiscPos *pos) {
    int second, minute;

    sector += 150;
    second = sector / 75;
    sector %= 75;
    pos->frame = TO_BCD(sector);
    minute = second / 60;
    second %= 60;
    pos->second = TO_BCD(second);
    pos->minute = TO_BCD(minute);
    return pos;
}

int CdPosToInt(DiscPos *pos) {
    u32 min = pos->minute;
    u32 sec = pos->second;
    u32 frame = pos->frame;
    return (FROM_BCD(min) * 60 + FROM_BCD(sec)) * 75 + FROM_BCD(frame) - 150;
}
