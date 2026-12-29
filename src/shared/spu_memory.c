typedef struct {
    unsigned int start, size;
} SoundBlock;

extern SoundBlock *gSpuBlocks;
extern volatile unsigned short *gSpuMemoryRegisters;
extern int gSpuBlockIndex, gSpuBlockCapacity, gSpuAddressShift;

int SpuInitMalloc(int count, SoundBlock *blocks) {
    if (count > 0) {
        gSpuBlocks = blocks;
        gSpuBlockIndex = 0;
        gSpuBlockCapacity = count;
        blocks->start = 0x40001010;
        gSpuAddressShift = ((gSpuMemoryRegisters[0xD6] & 14) >> 1) + 1;
        blocks->size = (0x10000 << gSpuAddressShift) - 0x1010;
        return count;
    }
    return 0;
}
