#include "gpu.h"

#define LINK_MASK 0x00FFFFFF
#define LENGTH_MASK 0xFF000000

void *NextPrim(u32 *packet) {
    return (void *)((*packet & LINK_MASK) | 0x80000000);
}

int IsEndPrim(u32 *packet) {
    return (*packet & LINK_MASK) == LINK_MASK;
}

typedef struct { unsigned addr : 24, len : 8; } Tag;
void AddPrim(u32 *table, void *packet) {
    u32 *tag = packet;
    ((Tag *)tag)->addr = ((Tag *)table)->addr;
    *table = (*table & LENGTH_MASK) | ((u32)packet & LINK_MASK);
}

void AddPrims(u32 *table, void *first, void *last) {
    u32 *tag = last;
    ((Tag *)tag)->addr = ((Tag *)table)->addr;
    *table = (*table & LENGTH_MASK) | ((u32)first & LINK_MASK);
}

void CatPrim(u32 *tag, void *next) {
    *tag = (*tag & LENGTH_MASK) | ((u32)next & LINK_MASK);
}

void TermPrim(u32 *tag) {
    *tag |= LINK_MASK;
}

void SetSemiTrans(u8 *packet, int enable) {
    if (enable) {
        packet[7] |= 2;
    } else {
        packet[7] &= ~2;
    }
}

void SetShadeTex(u8 *packet, int enable) {
    if (enable) {
        packet[7] |= 1;
    } else {
        packet[7] &= ~1;
    }
}

void SetPolyF3(u8 *packet) {
    packet[3] = 4;
    packet[7] = 0x20;
}

void SetPolyFT3(u8 *packet) {
    packet[3] = 7;
    packet[7] = 0x24;
}

void SetPolyG3(u8 *packet) {
    packet[3] = 6;
    packet[7] = 0x30;
}

void SetPolyGT3(u8 *packet) {
    packet[3] = 9;
    packet[7] = 0x34;
}

void SetPolyF4(u8 *packet) {
    packet[3] = 5;
    packet[7] = 0x28;
}

void SetPolyFT4(u8 *packet) {
    packet[3] = 9;
    packet[7] = 0x2C;
}

void SetPolyG4(u8 *packet) {
    packet[3] = 8;
    packet[7] = 0x38;
}

void SetPolyGT4(u8 *packet) {
    packet[3] = 12;
    packet[7] = 0x3C;
}

void SetSprt8(u8 *packet) {
    packet[3] = 3;
    packet[7] = 0x74;
}

void SetSprt16(u8 *packet) {
    packet[3] = 3;
    packet[7] = 0x7C;
}

void SetSprt(u8 *packet) {
    packet[3] = 4;
    packet[7] = 0x64;
}

void SetTile1(u8 *packet) {
    packet[3] = 2;
    packet[7] = 0x68;
}

void SetTile8(u8 *packet) {
    packet[3] = 2;
    packet[7] = 0x70;
}

void SetTile16(u8 *packet) {
    packet[3] = 2;
    packet[7] = 0x78;
}

void SetTile(u8 *packet) {
    packet[3] = 3;
    packet[7] = 0x60;
}

void SetBlockFill(u8 *packet) {
    packet[3] = 3;
    packet[7] = 0x02;
}

void SetLineF2(u8 *packet) {
    packet[3] = 3;
    packet[7] = 0x40;
}

void SetLineG2(u8 *packet) {
    packet[3] = 4;
    packet[7] = 0x50;
}

void SetLineF3(u8 *packet) {
    packet[3] = 5;
    packet[7] = 0x48;
    ((u32 *)packet)[5] = 0x55555555;
}

void SetLineG3(u8 *packet) {
    packet[3] = 7;
    packet[7] = 0x58;
    ((u32 *)packet)[7] = 0x55555555;
}

void SetLineF4(u8 *packet) {
    packet[3] = 6;
    packet[7] = 0x4C;
    ((u32 *)packet)[6] = 0x55555555;
}

void SetLineG4(u8 *packet) {
    packet[3] = 9;
    packet[7] = 0x5C;
    ((u32 *)packet)[9] = 0x55555555;
}

int MergePrim(u8 *first, u8 *second) {
    int length = first[3] + second[3] + 1;
    if (length > 32) {
        return -1;
    } else {
        first[3] = length;
        return 0;
    }
}
