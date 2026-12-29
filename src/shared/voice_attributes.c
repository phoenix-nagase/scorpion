typedef struct {
    unsigned int voices, mask;
    unsigned short left, right, fieldC, fieldE, pitch, field12;
    unsigned int start, repeat;
    unsigned short adsr2, adsr1;
} VoiceAttributes;

extern volatile unsigned short *gSpuRegisters;
extern int gSpuConvertAddress;

void writeVoiceAttributes(VoiceAttributes *attr) {
    int i;
    unsigned int mask = attr->mask;
    int all = !mask;
    unsigned int mode = (gSpuRegisters[0xD6] & 14) >> 1;
    for (i = 0; i < 24; i++) {
        unsigned bit = 1u << i;
        if (bit & attr->voices) {
            int off = i * 8;
            if (all || (mask & 1)) gSpuRegisters[off] = attr->left;
            if (all || (mask & 2)) gSpuRegisters[off + 1] = attr->right;
            if (all || (mask & 4)) gSpuRegisters[off + 2] = attr->pitch;
            if (all || (mask & 8)) {
                /* FAKE(asm): keep the shifted address in the store register. */
                register unsigned short value __asm__("$3");
                volatile unsigned short *dest;
                if (!gSpuConvertAddress) {
                    value = attr->start;
                    dest = &gSpuRegisters[off];
                } else {
                    unsigned int addr = attr->start;
                    if (mode && addr % mode) addr += mode;
                    value = addr >> (mode + 1);

                    dest = &gSpuRegisters[off];
                }
                dest[3] = value;
            }
            if (all || (mask & 16)) gSpuRegisters[off + 4] = attr->adsr1;
            if (all || (mask & 16)) gSpuRegisters[off + 5] = attr->adsr2;
            if (all || (mask & 256)) gSpuRegisters[off + 7] = attr->repeat;
        }
    }
}
