#ifndef SAVE_H
#define SAVE_H

#include "campaign.h"

typedef struct {
    unsigned int header[128];
    SaveSlot slots[8];
} SaveBlock;

#endif
