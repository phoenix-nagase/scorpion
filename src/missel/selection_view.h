#ifndef SELECTION_VIEW_H
#define SELECTION_VIEW_H

#include "scene.h"

typedef struct {
    int words[8];
} SelectionMatrix;

typedef struct {
    int flags;
    SelectionMatrix matrix;
    int rest[11];
} SelectionCoord;

typedef struct {
    int position[4];
    int scale[4];
    short angle[4];
    SelectionCoord coord;
} SelectionTransform;

typedef struct {
    int transform;
    int view[8];
    SelectionCoord *coord;
    int offset[4];
    int projection;
    SelectionOT *tables[2];
} SelectionView;

extern SelectionView gSelectionViews[];
extern unsigned int gSelectionViewCount, gSelectionViewOrder[];
extern int gSelectionFrame;

#endif
