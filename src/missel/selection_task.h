#ifndef SELECTION_TASK_H
#define SELECTION_TASK_H

#include "types.h"

typedef struct {
    unsigned type;
    u8 layer, flags;
    u16 fields[3];
    int data[16];
} SelectionNode;

typedef struct {
    unsigned type;
    u8 layer, flags;
    u16 fields[2];
    short count;
    SelectionNode *nodes;
} SelectionGroup;

typedef struct {
    unsigned type;
    short callback;
    u8 visible, active;
    u16 index, priority, layer;
    u8 flags, mode;
    int state[8];
    int count;
    SelectionGroup *groups;
} SelectionTask;

extern SelectionTask *gMenuContainerUsed[];
extern u8 gMenuContainerFlags[];

#endif
