#ifndef SELECTION_TRANSFORM_H
#define SELECTION_TRANSFORM_H

#include "vectors.h"
#include "selection_task.h"

typedef struct { int x, y, z, pad; } SelectionVector;
typedef struct { short x, y, z, pad; } SelectionAngles;
typedef struct { short m[3][3]; int t[3]; } TaskMatrix;
typedef struct { int dirty; TaskMatrix matrix; } TaskCoord;
typedef struct {
    unsigned type;
    u8 state[100];
    SelectionVector origin, position, relative;
    SelectionAngles rotation;
    SelectionVector scale, velocity;
    SelectionAngles spin;
    SelectionVector growth;
} SelectionModelGroup;
typedef struct {
    unsigned type;
    u8 state[2], active, pad;
    SelectionModelGroup *parent;
    SelectionVector position, origin;
    SelectionAngles rotation;
    SelectionVector scale;
    void *model;
    TaskCoord *coord;
} SelectionModelNode;
typedef struct {
    SelectionGroup base;
    int fields[2];
    MissionPoint origin, pivot, position;
    int rotation;
    MissionPoint scale, velocity;
    int spin;
    MissionPoint growth;
} SelectionSpriteGroup;
typedef struct {
    unsigned type;
    u8 state[20];
    MissionPoint origin, first, second, start, end, v1, v2;
} SelectionLineGroup;
typedef struct { int attr; short x, y, w, h; } SelectionRect;
typedef struct {
    u8 state[12];
    SelectionRect *shape;
    int flags;
    MissionPoint offset;
    SelectionLineGroup *parent;
} SelectionRectNode;
extern void addMissionVector(SelectionVector *, const SelectionVector *);
extern void subtractMissionVector(SelectionVector *, const SelectionVector *);
extern void addMissionShortVector(SelectionAngles *, const SelectionAngles *);
extern void narrowMissionVector(const SelectionVector *, SelectionAngles *);
extern void addMissionPoint(MissionPoint *, const MissionPoint *);
extern void subtractMissionPoint(MissionPoint *, const MissionPoint *);
extern void gteScaleColumns(TaskMatrix *, SelectionVector *);
extern void buildViewRotation(SelectionAngles *, TaskMatrix *);
extern void SetTransMatrix(TaskMatrix *), gsLoadRotation(TaskMatrix *);

#endif
