#include "vectors.h"

void addMissionVector(MissionVector *dst, const MissionVector *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

void addMissionPoint(MissionPoint *dst, const MissionPoint *src) {
    dst->x += src->x;
    dst->y += src->y;
}

void addMissionShortVector(MissionShortVector *dst, const MissionShortVector *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

void subtractMissionVector(MissionVector *dst, const MissionVector *src) {
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
}

void subtractMissionPoint(MissionPoint *dst, const MissionPoint *src) {
    dst->x -= src->x;
    dst->y -= src->y;
}

void divideMissionVector(MissionVector *vector, int divisor) {
    vector->x /= divisor;
    vector->y /= divisor;
    vector->z /= divisor;
}

extern void GsMapModelingData(unsigned int *);
extern void *gsBuildModelPackets(MissionModel *, void *);

void narrowMissionVector(const MissionVector *src, MissionShortVector *dst) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

unsigned int linkMissionModels(MissionMesh *mesh, MissionModel *models) {
    unsigned int count;
    unsigned int i;
    GsMapModelingData(&mesh->flags);
    count = mesh->count;
    for (i = 0; i < count; i++) {
        linkMissionObject(mesh->data, &models[i], i);
    }
    return i;
}

void *processMissionModels(unsigned int count, MissionModel *models, void *cursor) {
    unsigned int i;
    for (i = 0; i < count; i++) {
        cursor = gsBuildModelPackets(models, cursor);
        models++;
    }
    return cursor;
}

extern unsigned int gMissionWords[][5];

void copyMissionWords(unsigned int index, unsigned int count, const unsigned int *src) {
    unsigned int i;
    for (i = 0; i < count; i++) {
        gMissionWords[index][i] = src[i];
    }
}
