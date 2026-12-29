#ifndef LOADER_H
#define LOADER_H

#include "types.h"

typedef struct {
    u32 *first, *second, *third, *last;
} LoaderTables;

extern LoaderTables gLoaderActiveTables;
extern int gLoaderFrameIndex;
void flushLoaderText(void);

#endif
