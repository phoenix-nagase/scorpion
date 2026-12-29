#ifndef CALLBACK_H
#define CALLBACK_H

#include "cd.h"

typedef DmaCallback (*Setter)(int, DmaCallback);
typedef DmaCallback (*VBlankSetter)(DmaCallback);
typedef struct {
    int reserved;
    Setter dma;
    Setter interrupt;
    void (*reset)(void);
    void (*stop)(void);
    VBlankSetter vblank;
} CallbackOps;

extern CallbackOps *gCallbackOps;

#endif
