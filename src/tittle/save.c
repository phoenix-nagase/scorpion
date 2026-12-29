#include "save.h"

extern int cardPrepare(void *);
extern int cardRead(void *);
extern int cardWrite(void *);

int prepareSaveFile(void *buffer) {
    return cardPrepare(buffer);
}

int readSaveFile(void *buffer) {
    return cardRead(buffer);
}

int writeSaveFile(void *buffer) {
    return cardWrite(buffer);
}

short saveSlotChecksum(const unsigned short *words) {
    unsigned short sum = 0;
    unsigned int i;

    for (i = 0; i < 197; i++) {
        sum += *words++ + i;
    }
    return (short)sum;
}

extern int savePrintf(const char *, ...);
extern const char gChecksumErrorFormat[];

void validateSaveSlots(SaveBlock *block) {
    SaveSlot *slot = block->slots;
    int i;

    for (i = 0; i < 8; i++, slot++) {
        if (slot->checksum != saveSlotChecksum((const unsigned short *)slot)) {
            savePrintf(gChecksumErrorFormat, i, slot->checksum, saveSlotChecksum((const unsigned short *)slot));
            slot->flags[0] = 0;
            slot->flags[1] = 0;
            slot->flags[2] = 0;
            slot->flags[3] = 0;
            slot->flags[4] = 0;
            slot->flags[5] = 0;
            slot->flags[6] = 0;
            slot->flags[7] = 0;
            slot->flags[8] = 0;
            slot->flags[9] = 0;
            slot->flags[10] = 0;
            slot->flags[11] = 0;
            slot->flags[12] = 0;
            slot->flags[13] = 0;
            slot->flags[14] = 0;
            slot->flags[15] = 0;
            slot->flags[16] = 0;
            slot->flags[17] = 0;
            slot->checksum = saveSlotChecksum((const unsigned short *)slot);
        }
    }
}

void readSaveSlot(const SaveBlock *block, SaveSlot *slot, int index) {
    unsigned int offset = sizeof(block->header) + index * sizeof(SaveSlot);
    const SaveSlot *source = (const SaveSlot *)((const unsigned char *)block + offset);

    *slot = *source;
}

void writeSaveSlot(SaveBlock *block, const SaveSlot *slot, int index) {
    unsigned int offset = sizeof(block->header) + index * sizeof(SaveSlot);
    SaveSlot *dest = (SaveSlot *)((unsigned char *)block + offset);

    *dest = *slot;
}
