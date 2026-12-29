typedef struct {
    unsigned int start, size;
} SoundBlock;

extern SoundBlock *gSpuBlocks;
extern volatile unsigned short *gSpuMemoryRegisters;
extern int gSpuBlockIndex, gSpuBlockCapacity, gSpuAddressShift;
extern void coalesceSpuBlocks(void);
extern char gSpuBlockFormat[];
extern int bootPrintf(const char *, ...);

int spuHasBlockAtOrAbove(unsigned int address) {
    int i;
    for (i = 0;; i++) {
        unsigned int start = gSpuBlocks[i].start;
        if (!(start & 0x80000000)) {
            if (start & 0x40000000) break;
            start &= 0x0FFFFFFF;
            if (start >= address || start + gSpuBlocks[i].size > address) return 1;
        }
    }
    return 0;
}

int spuHasBlockAtOffset(unsigned int address) {
    int i;
    address <<= gSpuAddressShift;
    for (i = 0;; i++) {
        unsigned int start = gSpuBlocks[i].start;
        if (!(start & 0x80000000)) {
            if (start & 0x40000000) break;
            start &= 0x0FFFFFFF;
            if (start >= address || start + gSpuBlocks[i].size > address) return 1;
        }
    }
    return 0;
}

void SpuFree(unsigned int address) {
    int i;
    for (i = 0; i < gSpuBlockCapacity; i++) {
        if (gSpuBlocks[i].start & 0x40000000) break;
        if (gSpuBlocks[i].start == address) {
            gSpuBlocks[i].start |= 0x80000000;
            break;
        }
    }
    coalesceSpuBlocks();
}

void dumpSpuBlocks(void) {
    int i;
    for (i = 0; i <= gSpuBlockCapacity; i++) {
        bootPrintf(gSpuBlockFormat, i, gSpuBlocks[i].start, gSpuBlocks[i].size, gSpuBlocks[i].size);
        if (gSpuBlocks[i].start & 0x40000000) break;
    }
}
