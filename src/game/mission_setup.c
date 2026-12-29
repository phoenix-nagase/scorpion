#include "types.h"

typedef struct { u8 pad00[0x24]; int model; } MissionObject;
typedef struct { int mode, a, b, c; } MissionSetup;

extern int gModelModes[];
extern int gMissionIndex;
extern MissionSetup gMissionSetups[][3];

extern void initMissionBehavior(MissionObject *, int);
extern void setMissionParameters(MissionObject *, int, int, int, int);

void configureMissionObject(MissionObject *obj, int model, int slot) {
    obj->model = model;
    initMissionBehavior(obj, gModelModes[model]);
    setMissionParameters(obj, gMissionSetups[gMissionIndex][slot].mode,
                  gMissionSetups[gMissionIndex][slot].a,
                  gMissionSetups[gMissionIndex][slot].b,
                  gMissionSetups[gMissionIndex][slot].c);
}
