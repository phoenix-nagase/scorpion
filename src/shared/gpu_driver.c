#include "gpu.h"
#include "cd.h"

extern volatile u32 *gGpuDataPort, *gGpuControlPort, *gGpuDmaAddress, *gGpuDmaBlock, *gGpuDmaControl;
extern u32 gGpuControlCache[];
int gpuEnqueue(GpuCommand, void *, int, u32);

void gpuWriteControl(u32 command) {
    *gGpuControlPort = command;
    gGpuControlCache[command >> 24] = command & 0xffffff;
}

u32 gpuGetControl(u32 index) {
    return (index << 24) | gGpuControlCache[index];
}

int gpuSend(u32 *commands, int count) {
    u32 temp[1]; /* FAKE(pad): retain the eight-byte stack frame */
    *gGpuControlPort = 0x04000000;
    while (count--)
        *gGpuDataPort = *commands++;
    return 0;
}

void gpuDrawList(u32 *table) {
    *gGpuControlPort = 0x04000002;
    *gGpuDmaAddress = (u32)table;
    *gGpuDmaBlock = 0;
    *gGpuDmaControl = 0x01000401;
}

u32 gpuReadRegister(int index) {
    *gGpuControlPort = 0x10000000 | index;
    return *gGpuDataPort & 0xffffff;
}

int gpuSubmit(GpuCommand command, u32 *packet, u32 arg) {
    return gpuEnqueue(command, packet, 0, arg);
}

extern volatile int gGpuHead, gGpuTail;
typedef struct {
    GpuCommand command;
    void *packet;
    u32 *arg;
    volatile u32 data[16];
} GpuQueueEntry;
extern volatile GpuQueueEntry gGpuEntries[];
int setInterruptMask(int); /* PROTO: driver uses full-width mask arguments */
DmaCallback cdSetInterrupt(int, DmaCallback);
void gpuStartTimeout(void);
int gpuCheckTimeout(void);
int gpuDrainQueue(void);
int gpuSync(int);

int gpuEnqueue(GpuCommand command, void *packet, int size, u32 arg) {
    int i, next, mask;
    GpuQueueEntry *entry;
    mask = setInterruptMask(0);
    if (!gGpuQueue) {
        gpuSync(0);
        command(packet, (u32 *)arg);
        setInterruptMask(mask);
        return 0;
    }
    if (gGpuHead == gGpuTail && !(*gGpuDmaControl & 0x01000000)) {
        if (gGpuCallback)
            cdSetInterrupt(2, (void (*)(void))gpuDrainQueue);
        while (!(*gGpuControlPort & 0x10000000)) {}
        command(packet, (u32 *)arg);
        setInterruptMask(mask);
        return 0;
    }
    next = (gGpuHead + 1) & 63;
    if (next == gGpuTail) {
        gpuStartTimeout();
        while (next == gGpuTail) {
            if (gpuCheckTimeout()) {
                setInterruptMask(mask);
                return -1;
            }
            gpuDrainQueue();
        }
    }
    entry = (GpuQueueEntry *)&gGpuEntries[gGpuHead];
    gGpuHead = next;
    entry->command = 0;
    if (size) {
        for (i = 0; i < size / 4; i++)
            entry->data[i] = ((u32 *)packet)[i];
        entry->packet = (void *)entry->data;
    } else {
        entry->packet = packet;
    }
    entry->arg = (u32 *)arg;
    entry->command = command;
    gpuDrainQueue();
    setInterruptMask(mask);
    return (gGpuHead - gGpuTail) & 63;
}

int gpuResetDriver(int);
int bootPrintf(const char *, ...);
extern char gGpuQueueError[];
int isHandlingInterrupt(void); /* PROTO: test the full return register */

int gpuDrainQueue(void) {
    int mask = setInterruptMask(0);
    int result;
    for (;;) {
        if (gGpuHead == gGpuTail) {
            if (!gGpuCallback)
                cdSetInterrupt(2, 0);
            result = 0;
            break;
        }
        if (*gGpuDmaControl & 0x01000000) {
            cdSetInterrupt(2, (void (*)(void))gpuDrainQueue);
            result = 1;
            break;
        }
        if (gGpuEntries[gGpuTail].command) {
            while (!(*gGpuControlPort & 0x10000000)) {}
            gGpuEntries[gGpuTail].command(gGpuEntries[gGpuTail].packet, gGpuEntries[gGpuTail].arg);
            gGpuEntries[gGpuTail].command = 0;
            gGpuTail = (gGpuTail + 1) & 63;
        } else {
            gpuResetDriver(1);
            bootPrintf(gGpuQueueError);
            result = -1;
            break;
        }
    }
    if (gGpuCallback && isHandlingInterrupt() && !result && !(*gGpuDmaControl & 0x01000000)) {
        gpuStartTimeout();
        while (!(*gGpuControlPort & 0x04000000)) {
            if (gpuCheckTimeout())
                break;
        }
        setInterruptMask(mask);
        gGpuCallback();
    } else {
        setInterruptMask(mask);
    }
    return result;
}

extern volatile u32 *gGpuDmaPriority;

int gpuResetDriver(int mode) {
    int i, mask;
    mask = setInterruptMask(0);
    cdSetInterrupt(2, 0);
    gGpuHead = gGpuTail = 0;
    for (i = 0; i <= 63; i++)
        gGpuEntries[i].command = 0;

    switch (mode) {
    case 0:
        *gGpuDmaControl = 0x401;
        *gGpuDmaPriority |= 0x800;
        *gGpuControlPort = 0;
        break;
    case 1:
        *gGpuDmaControl = 0x401;
        *gGpuDmaPriority |= 0x800;
        *gGpuControlPort = 0x02000000;
        *gGpuControlPort = 0x01000000;
        break;
    }
    *gGpuDataPort = (*gGpuControlPort & 0x3fff) | 0xe1001000;
    setInterruptMask(mask);
    return (*gGpuControlPort >> 12) & 1;
}

int gpuSync(int mode) {
    if (!mode) {
        if (!gGpuCallback)
            cdSetInterrupt(2, 0);
        gpuStartTimeout();
        while (gGpuHead != gGpuTail) {
            if (!(*gGpuDmaControl & 0x01000000))
                gpuDrainQueue();
            if (gpuCheckTimeout())
                return -1;
        }
        while (*gGpuDmaControl & 0x01000000) {
            if (gpuCheckTimeout())
                return -1;
        }
        while (!(*gGpuControlPort & 0x04000000)) {
            if (gpuCheckTimeout())
                return -1;
        }
        return 0;
    }
    if (gGpuHead != gGpuTail && !(*gGpuDmaControl & 0x01000000))
        gpuDrainQueue();
    if (*gGpuDmaControl & 0x01000000)
        return 1;
    if (!(*gGpuControlPort & 0x04000000))
        return 1;
    return 0;
}

extern char gGpuTimeoutFormat[];
extern int gGpuDeadline, gGpuPolls;
int VSync(int);
void gpuStartTimeout(void) {
    gGpuDeadline = VSync(-1) + 240;
    gGpuPolls = 0;
}

int gpuCheckTimeout(void) {
    int mask, i;
    if (VSync(-1) > gGpuDeadline || gGpuPolls++ > 0x780000) {
        *gGpuControlPort;
        bootPrintf(gGpuTimeoutFormat, (gGpuHead - gGpuTail) & 63, *gGpuControlPort, *gGpuDmaControl, *gGpuDmaAddress);
        mask = setInterruptMask(0);
        cdSetInterrupt(2, 0);
        gGpuHead = gGpuTail = 0;
        for (i = 0; i <= 63; i++)
            gGpuEntries[i].command = 0;
        *gGpuDmaControl = 0x401;
        *gGpuDmaPriority |= 0x800;
        *gGpuControlPort = 0x02000000;
        *gGpuControlPort = 0x01000000;
        *gGpuDataPort = (*gGpuControlPort & 0x3fff) | 0xe1001000;
        setInterruptMask(mask);
        *gGpuControlPort;
        return -1;
    }
    return 0;
}

void gpuFillBytes(u8 *ptr, u8 value, int length) {
    u32 temp[1]; /* FAKE(pad): retain the eight-byte stack frame */
    while (length--)
        *ptr++ = value;
}
