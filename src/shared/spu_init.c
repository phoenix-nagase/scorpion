typedef struct {
    unsigned int voices, mask;
    unsigned short left, right, fieldC, fieldE, pitch, field12;
    unsigned int start, repeat;
    unsigned short adsr2, adsr1;
} VoiceAttributes;

extern volatile unsigned short *gSpuRegisters;
extern volatile unsigned int *gSpuDmaPriority;
extern unsigned short gSpuTransferAddress;
extern int gSpuTimeout, gSpuDmaMode, gSpuConvertAddress, gSpuTransferDone;
extern volatile int gSpuTransferState;
extern void (*volatile gSpuTransferCallback)(void);
extern char gSpuWriteFormat[], gSpuInitTimeoutFormat[], gSpuInitBlock[];
extern int bootPrintf(const char *, ...);
extern void spuManualWrite(void *, unsigned int);
extern void writeVoiceAttributes(VoiceAttributes *);

#define WAIT() do { \
    volatile unsigned int *p; \
    counter[1] = 13; \
    counter[0] = 0; \
    p = counter; \
    while ((int)p[0] < 240) { \
        p[1] *= 3; \
        p[0]++; \
    } \
} while (0)

int initializeSpuRegisters(int hot) {
    VoiceAttributes attr;
    volatile unsigned int counter[2];
    gSpuDmaMode = 1;
    gSpuConvertAddress = 0;
    gSpuTransferAddress = 0;
    *gSpuDmaPriority |= 0xB0000;
    gSpuRegisters[0xD5] = 0;
    WAIT();
    gSpuTimeout = 0;
    while (gSpuRegisters[0xD7] & 0x7FF) {
        if (++gSpuTimeout > 5000) {
            bootPrintf(gSpuWriteFormat, gSpuInitTimeoutFormat);
            break;
        }
    }
    gSpuRegisters[0xD6] = 4;
    gSpuRegisters[0xC0] = 0;
    gSpuRegisters[0xC1] = 0;
    gSpuRegisters[0xC2] = 0;
    gSpuRegisters[0xC3] = 0;
    gSpuRegisters[0xC6] = 0xFFFF;
    gSpuRegisters[0xC7] = 0xFFFF;
    gSpuRegisters[0xCC] = 0;
    gSpuRegisters[0xCD] = 0;
    if (!hot) {
        gSpuRegisters[0xC8] = 0;
        gSpuRegisters[0xC9] = 0;
        gSpuRegisters[0xCA] = 0;
        gSpuRegisters[0xCB] = 0;
        gSpuRegisters[0xD8] = 0;
        gSpuRegisters[0xD9] = 0;
        gSpuRegisters[0xDA] = 0;
        gSpuRegisters[0xDB] = 0;
        gSpuTransferAddress = 0x200;
        spuManualWrite(gSpuInitBlock, 16);
        attr.voices = ~0u;
        attr.mask = 31;
        attr.left = 0;
        attr.right = 0;
        attr.pitch = 0x3FFF;
        attr.start = 0x200;
        *(unsigned int *)&attr.adsr2 = 0;
        gSpuConvertAddress = 0;
        writeVoiceAttributes(&attr);
        gSpuRegisters[0xC4] |= 0xFFFF;
        gSpuRegisters[0xC5] |= 0xFF;
        WAIT();
        WAIT();
        WAIT();
        WAIT();
        (void)gSpuRegisters[0xC6];
        __asm__("nop"); /* FAKE(asm): keep the delay after the key-off read */
        gSpuRegisters[0xC6] = 0xFFFF;
        gSpuRegisters[0xC7] |= 0xFF;
        WAIT();
        WAIT();
        WAIT();
        WAIT();
    }
    gSpuRegisters[0xD5] = 0xC000;
    gSpuTransferDone = 1;
    gSpuTransferCallback = 0;
    gSpuTransferState = 0;
    return 0;
}
