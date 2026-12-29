#ifndef SCENE_H
#define SCENE_H

typedef struct {
    int depth;
    unsigned int *tags;
    int unknown[3];
} SelectionOT;

extern SelectionOT gSelectionSmallTable[2], gSelectionTableB[2], gSelectionTableA[2];
extern unsigned int gSelectionSmallTags[2][16], gSelectionTagsB[2][4096], gSelectionTagsA[2][4096];
void initSelectionDevices(void);
void initSelectionDisplay(void);
void setupSelectionLights(void);

#endif
