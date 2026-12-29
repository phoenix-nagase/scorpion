#include "boot.h"

typedef struct {
    u8 pad[0x1C4];
    volatile int address; /* FAKE(expr): keep the address store before loading the bank. */
    volatile u16 bank; /* FAKE(expr): reload the bank number as an unsigned halfword. */
    s16 list[21];
} LoaderResourceState;

extern LoaderResourceState *gLoaderState;
extern int gLoaderBankStep;
extern unsigned gLoaderBusy, gLoaderFilesRead, gLoaderStep, gLoaderBatchSize;
extern s16 *gLoaderBatch, *gLoaderRequests, *gLoaderAppend;
extern char gLoaderBankError[], gLoaderSampleError[];

void loadLoaderImages(u32 **, u16);
int processLoaderFiles(unsigned);
s16 openSoundBankAt(void *, s16, unsigned);
s16 transferSoundBank(void *, s16);
s16 SsVabTransCompleted(s16);
void SsVabClose(s16);

int handleLoaderImages(int *data) {
    int pad; /* FAKE(pad): reserve the original frame. */
    int count = *data;
    int *cursor = data + 1;
    int i;

    for (i = 0; i < count; i++, cursor++)
        *cursor = (int)data + *cursor;
    loadLoaderImages((u32 **)(data + 1), count);
    return 1;
}

int handleLoaderBank(void *data) {
    gLoaderState->bank = openSoundBankAt(data, -1, 0x1010);
    if ((s16)gLoaderState->bank == -1) {
        bootPrintf(gLoaderBankError);
        return 0;
    }
    return 1;
}

int handleLoaderSamples(void *data) {
    switch (gLoaderBankStep) {
    case 0:
        if (transferSoundBank(data, gLoaderState->bank) == -1) {
            bootPrintf(gLoaderSampleError);
            return 0;
        }
        SsVabTransCompleted(1);
        gLoaderBankStep++;
        return 0;
    case 1:
        if (SsVabTransCompleted(0)) {
            gLoaderState->address = 0x1010;
            SsVabClose(gLoaderState->bank);
            gLoaderBankStep = 0;
            return 1;
        }
        return 0;
    }
}

int updateLoaderResources(void) {
    unsigned i;
    s16 id;

    gLoaderRequests = gLoaderState->list;
    if (*gLoaderRequests) {
        switch (gLoaderStep) {
        case 0:
            gLoaderBusy = 1;
            gLoaderBatch = gLoaderRequests;
            gLoaderStep++;
            break;
        case 1:
            id = *gLoaderBatch;
            if (!id) {
                gLoaderStep = 5;
                break;
            }
            if (id < 0) {
                gLoaderBatchSize = id & 0x7FFF;
                gLoaderBatch++;
            } else {
                gLoaderBatchSize = 1;
            }
            gLoaderStep++;
            break;
        case 2:
            for (i = 0; i < gLoaderBatchSize; i++) {
                gRequestIds[i] = gLoaderBatch[i];
                gLoaderFilesRead++;
            }
            gRequestCount = gLoaderBatchSize;
            gLoaderStep++;
            break;
        case 3:
            if (!gRequestCount)
                gLoaderStep++;
            break;
        case 4:
            if (processLoaderFiles(gLoaderBatchSize)) {
                gLoaderStep = 1;
                gLoaderBatch += gLoaderBatchSize;
            }
            break;
        case 5:
            gLoaderStep = 0;
            gLoaderBusy = 0;
            *gLoaderRequests = 0;
            break;
        }
    }
    return gLoaderBusy;
}

void appendLoaderResources(unsigned count, s16 *src) {
    unsigned i;
    int pad; /* FAKE(pad): reserve the original frame. */
    for (i = 0; i < count; i++) {
        s16 value = *src++;
        *gLoaderAppend++ = value;
    }
    *gLoaderAppend = 0;
}
