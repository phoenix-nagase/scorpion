#include "vectors.h"

void linkMissionObject(unsigned int *objects, MissionModel *model, unsigned int index) {
    model->words[2] = (unsigned int)&objects[index * 7];
    model->words[0] = 0;
}
