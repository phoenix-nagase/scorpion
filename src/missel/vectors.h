#ifndef MISSEL_VECTORS_H
#define MISSEL_VECTORS_H

typedef struct {
    int x, y, z;
} MissionVector;

typedef struct {
    short x, y, z;
} MissionShortVector;

typedef struct {
    short x, y;
} MissionPoint;

typedef struct {
    unsigned int words[5];
} MissionModel;

typedef struct {
    unsigned int id;
    unsigned int flags;
    unsigned int count;
    unsigned int data[1];
} MissionMesh;

void linkMissionObject(unsigned int *, MissionModel *, unsigned int);

#endif
