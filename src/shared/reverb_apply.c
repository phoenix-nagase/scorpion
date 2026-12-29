typedef struct {
    unsigned mask, mode;
    short left, right;
    int delay, feedback;
} ReverbSettings;

typedef struct {
    unsigned mask;
    unsigned short r[32];
} ReverbBlock;

extern ReverbBlock gReverbPresets[];
extern unsigned short *gReverbRegisters;
extern volatile int gSpuWorkArea;
extern int gSpuDefaultParam[], gSpuReverbAddress, gSpuState98, gSpuState9C, gSpuHandle;
extern short gSpuState94, gSpuState96;
extern int spuControl(int, int, void *), spuHasBlockAtOffset(int), clearReverbArea(unsigned);

static inline void copyReverb(ReverbBlock *out, ReverbBlock *in) {
    unsigned char *src = (unsigned char *)in;
    unsigned char *dst = (unsigned char *)out;
    int count = 68;
    while (count--) *dst++ = *src++;
}

int applyReverb(ReverbSettings *attr) {
    ReverbBlock block;
    int active, disable;
    int clear = 0, modeSet = 0, delaySet = 0, feedbackSet = 0;
    int mask = attr->mask, all = !mask;
    unsigned mode;
    int loaded;
    int delay;
    block.mask = 0;
    if (all || (mask & 1)) {
        mode = attr->mode;
        if (mode & 256) {
            mode &= ~256;
            clear = 1;
        }
        if (mode >= 10) return -1;
        if (spuHasBlockAtOffset(gSpuDefaultParam[mode])) return -1;
        modeSet = 1;
        gSpuWorkArea = mode;
        loaded = gSpuWorkArea;
        gSpuReverbAddress = gSpuDefaultParam[loaded];
        copyReverb(&block, &gReverbPresets[loaded]);
        switch (gSpuWorkArea) {
        case 7: gSpuState98 = gSpuState9C = 255; break;
        case 8: gSpuState9C = 0; gSpuState98 = 255; break;
        default: gSpuState98 = gSpuState9C = 0; break;
        }
    }
    if (all || (mask & 8)) {
        switch (gSpuWorkArea) {
        case 7:
        case 8:
            delaySet = 1;
            if (!modeSet) {
                /* FAKE(asm): preserve register choice and access order. */
                __asm__("" ::: "memory");
                copyReverb(&block, &gReverbPresets[gSpuWorkArea]);
                block.mask = 0x0C011C00;
            }
            gSpuState98 = attr->delay;
            block.r[10] = (gSpuState98 << 13) / 127 - block.r[0];
            delay = (gSpuState98 << 12) / 127;
            block.r[11] = delay - block.r[1];
            block.r[12] = delay + block.r[13];
            block.r[16] = delay + block.r[17];
            block.r[26] = delay + block.r[28];
            block.r[27] = delay + block.r[29];
            break;
        default: gSpuState98 = 0; break;
        }
    }
    if (all || (mask & 16)) {
        switch (gSpuWorkArea) {
        case 7:
        case 8:
            feedbackSet = 1;
            if (!modeSet) {
                /* FAKE(asm): preserve register choice and access order. */
                __asm__("" ::: "memory");
                if (!delaySet) {
                    copyReverb(&block, &gReverbPresets[gSpuWorkArea]);
                    block.mask = 128;
                } else block.mask |= 128;
            }
            gSpuState9C = attr->feedback;
            block.r[7] = gSpuState9C * 33024 / 127;
            break;
        default: gSpuState9C = 0; break;
        }
    }
    if (modeSet) {
        spuControl(gSpuHandle, 0x6a, &active);
        if (active) {
            disable = 0;
            spuControl(gSpuHandle, 0x60, &disable);
        }
        /* FAKE(goto): keep the depth reset after the update path. */
        goto reset;
    } else {
        if (all || (mask & 2)) {
            gReverbRegisters[194] = attr->left;
            gSpuState94 = attr->left;
        }
        if (all || (mask & 4)) {
            gReverbRegisters[195] = attr->right;
            gSpuState96 = attr->right;
        }
    }
    /* FAKE(goto): keep the depth reset after the update path. */
    goto finish;
reset:
    {
        gReverbRegisters[194] = 0;
        gReverbRegisters[195] = 0;
        /* FAKE(asm): preserve register choice and access order. */
        __asm__ volatile("# depth");
        gSpuState94 = 0;
        gSpuState96 = 0;
    }
finish:
    if (modeSet || delaySet || feedbackSet) spuControl(gSpuHandle, 0x63, &block);
    if (clear) clearReverbArea(gSpuWorkArea);
    if (modeSet) {
        spuControl(gSpuHandle, 0x61, &gSpuReverbAddress);
        if (active) spuControl(gSpuHandle, 0x60, &active);
    }
    return 0;
}
