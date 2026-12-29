#include "spu_state.h"

extern unsigned short gSpuTransferAddress;
extern int gSpuTimeout, gSpuDmaMode, gSpuReading;
extern volatile unsigned *gSpuDelay, *gSpuDmaInterrupt, *gSpuDmaPriority;
extern volatile unsigned *gSpuDmaAddress, *gSpuDmaBlock, *gSpuDmaControl;
extern char gSpuWriteFormat[], gSpuIrqMessage[];
extern int bootPrintf(const char *, ...);
extern void setSpuIrqCallback(void *);
extern void writeReverbParameters(void *);
extern void writeSpuState(void *);
extern void readSpuState(void *);

#define CTRL gSpuRegisters[0xD5]
#define WORD (*(int *)data)
#define LOW (*(unsigned short *)data)
#define HIGH (((unsigned char *)data)[2])

int spuControl(int handle, unsigned op, void *data) {
    int value, tmp;
    /* FAKE(asm): constrain the temporary register for the SPU access. */
    register unsigned short flag __asm__("$2");
    /* FAKE(asm): constrain the temporary register for the SPU access. */
    register int mask __asm__("$3");
    /* FAKE(asm): constrain the temporary register for the SPU access. */
    register unsigned short reg __asm__("$4");
    /* FAKE(asm): constrain the temporary register for the SPU access. */
    register volatile unsigned short *regs __asm__("$2");
    int shift;
    /* FAKE(asm): constrain the temporary register for the SPU access. */
    register int v __asm__("$2");
    gSpuRegisters[0xD7];
    shift = (gSpuRegisters[0xD6] & 14) >> 1;
    switch (op) {
    case 1:
        if (!data) CTRL |= 0x4000;
        else CTRL &= ~0x4000;
        break;
    case 2:
        if ((CTRL & 0x4000)) WORD = 0;
        else WORD = 1;
        break;
    case 0x10:
        if (!data) {
            reg = CTRL;
            value = reg & ~0x40;
            CTRL = value;
            gSpuTimeout = 0;
            while (CTRL & 0x40) {
                /* FAKE(goto): share the IRQ timeout handler. */
                if (++gSpuTimeout > 5000) goto timeout;
            }
        } else {
            reg = CTRL;
            value = reg | 0x40;
            CTRL = value;
            gSpuTimeout = 0;
            while (!(CTRL & 0x40)) {
                /* FAKE(goto): share the IRQ timeout handler. */
                if (++gSpuTimeout > 5000) goto timeout;
            }
        }
        break;
    case 0x16:
        if ((CTRL & 0x40)) WORD = 1;
        else WORD = 0;
        break;
    case 0x13:
        value = WORD;
        if (shift && value % shift) value += shift;
        gSpuRegisters[0xD2] = (value >>= shift + 1);
        break;
    case 0x14:
        reg = gSpuRegisters[0xD2];
        value = reg;
        WORD = (value <<= shift + 1);
        break;
    case 0x15:
        setSpuIrqCallback(data);
        break;
    case 0x2B:
        value = WORD;
        if (shift && value % shift) value += shift;
        gSpuTransferAddress = (value >>= shift + 1);
        break;
    case 0x2D:
        WORD = gSpuTransferAddress << (shift + 1);
        break;
    case 0x21:
    case 0x2E:
        gSpuDmaMode = WORD;
        break;
    case 0x2F:
        WORD = gSpuDmaMode;
        break;
    case 0x40:
        reg = gSpuRegisters[0xC8];
        value = reg;
        v = value | LOW;
        /* FAKE(asm): constrain the temporary register for the SPU access. */
        __asm__("" : "=r"(v) : "0"(v));
        value = v;
        gSpuRegisters[0xC8] = value;
        reg = gSpuRegisters[0xC9];
        value = reg;
        value |= HIGH;
        gSpuRegisters[0xC9] = value;
        break;
    case 0x41:
        WORD = ((gSpuRegisters[0xC9] & 255) << 16) | gSpuRegisters[0xC8];
        break;
    case 0x42:
        reg = gSpuRegisters[0xC8];
        value = reg;
        value &= ~LOW;
        gSpuRegisters[0xC8] = value;
        reg = gSpuRegisters[0xC9];
        value = reg;
        value &= ~HIGH;
        gSpuRegisters[0xC9] = value;
        break;
    case 0x50:
        reg = CTRL;
        value = reg;
        mask = value & 0xC0FF;
        CTRL = (value = mask | ((LOW & 63) << 8));
        break;
    case 0x51:
        LOW = (CTRL & 0x3F00) >> 8;
        break;
    case 0x52:
        gSpuRegisters[0xCA] |= LOW;
        tmp = HIGH;
        gSpuRegisters[0xCB] = gSpuRegisters[0xCB] | tmp;
        break;
    case 0x53:
        WORD = ((gSpuRegisters[0xCB] & 255) << 16) | gSpuRegisters[0xCA];
        break;
    case 0x54:
        gSpuRegisters[0xCA] &= ~LOW;
        gSpuRegisters[0xCB] &= ~HIGH;
        break;
    case 0x60:
        reg = CTRL;
        value = reg;
        mask = value & 0xFF7F;
        CTRL = (value = mask | ((LOW & 1) << 7));
        break;
    case 0x6A:
        reg = CTRL;
        flag = reg & 128;
        if (flag) WORD = 1;
        else WORD = 0;
        break;
    case 0x61:
        gSpuRegisters[0xD1] = LOW;
        break;
    case 0x68:
        value = WORD;
        if (shift && value % shift) value += shift;
        gSpuRegisters[0xD1] = (value >>= shift + 1);
        break;
    case 0x69:
        reg = gSpuRegisters[0xD1];
        value = reg;
        WORD = (value <<= shift + 1);
        break;
    case 0x63:
        writeReverbParameters(data);
        break;
    case 0x65:
        reg = gSpuRegisters[0xCC];
        value = reg;
        v = value | LOW;
        /* FAKE(asm): constrain the temporary register for the SPU access. */
        __asm__("" : "=r"(v) : "0"(v));
        value = v;
        gSpuRegisters[0xCC] = value;
        reg = gSpuRegisters[0xCD];
        value = reg;
        value |= HIGH;
        gSpuRegisters[0xCD] = value;
        break;
    case 0x66:
        WORD = ((gSpuRegisters[0xCD] & 255) << 16) | gSpuRegisters[0xCC];
        break;
    case 0x67:
        regs = gSpuRegisters;
        /* FAKE(asm): constrain the temporary register for the SPU access. */
        __asm__("" : "=r"(regs) : "0"(regs));
        reg = regs[0xCC];
        value = reg;
        value &= ~LOW;
        regs[0xCC] = value;
        reg = regs[0xCD];
        value = reg;
        value &= ~HIGH;
        regs[0xCD] = value;
        break;
    case 0x100:
        writeSpuState(data);
        break;
    case 0x101:
        readSpuState(data);
        break;
    case 0x204:
        gSpuRegisters[0xC4] = LOW;
        gSpuRegisters[0xC5] = HIGH;
        break;
    case 0x203:
        gSpuRegisters[0xC6] = LOW;
        gSpuRegisters[0xC7] = HIGH;
        break;
    case 0x210:
        gSpuRegisters[0xD3] = 0;
        CTRL |= 0x30;
        *gSpuDelay = (*gSpuDelay & 0xF0FFFFFF) | 0x22000000;
        *gSpuDmaInterrupt |= 0x900000;
        *gSpuDmaPriority |= 0x80000;
        *gSpuDmaAddress = (unsigned)data;
        *gSpuDmaBlock = 0x400010;
        gSpuReading = 1;
        *gSpuDmaControl = 0x1000200;
        if (gSpuRegisters[0xD7] & 0x800) return 0;
        return 1;
    case 0x212:
        gSpuRegisters[0xD3] = 0;
        CTRL |= 0x30;
        *gSpuDelay = (*gSpuDelay & 0xF0FFFFFF) | 0x22000000;
        *gSpuDmaInterrupt |= 0x900000;
        *gSpuDmaPriority |= 0x80000;
        *gSpuDmaAddress = (unsigned)data;
        *gSpuDmaBlock = 0x200010;
        gSpuReading = 1;
        *gSpuDmaControl = 0x1000200;
        if (gSpuRegisters[0xD7] & 0x800) return 0;
        return 1;
    case 0x213:
        gSpuRegisters[0xD3] = 0x100;
        CTRL |= 0x30;
        *gSpuDelay = (*gSpuDelay & 0xF0FFFFFF) | 0x22000000;
        *gSpuDmaInterrupt |= 0x900000;
        *gSpuDmaPriority |= 0x80000;
        *gSpuDmaAddress = (unsigned)data + 0x800;
        *gSpuDmaBlock = 0x200010;
        gSpuReading = 1;
        *gSpuDmaControl = 0x1000200;
        if (gSpuRegisters[0xD7] & 0x800) return 0;
        return 1;
    }
    return 0;
timeout:
    bootPrintf(gSpuWriteFormat, gSpuIrqMessage);
    return 0;
}
