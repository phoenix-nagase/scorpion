#ifndef SAVE_H
#define SAVE_H

typedef struct {
    unsigned int payload[94];
    unsigned char flags[18];
    short checksum;
} SaveSlot;

typedef struct {
    unsigned int header[128];
    SaveSlot slots[8];
} SaveBlock;

#endif
