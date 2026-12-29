#include "vectors.h"
#include "types.h"

extern int gSelectionPadLock;
extern int gSelectionModelIds[], gSelectionAltModelIds[], gSelectionTextureIds[], gSelectionAltTextureIds[];
extern MissionModel gSelectionPlaneModels[], gSelectionAltPlaneModels[];
extern u8 gSelectionTextureBuffer[], gSelectionModelRoot[], gSelectionModelView[];
extern void *gSelectionModelEnd;
u8 **gSelectionTextures;
MissionMesh **gSelectionMeshes;
void *gSelectionModelStorage;
extern int unpackSelectionChunk(u8 *, u8 *, unsigned);
extern void uploadSelectionTextures(u8 **, u16);
extern unsigned linkMissionModels(MissionMesh *, MissionModel *);
extern void *processMissionModels(unsigned, MissionModel *, void *);
extern void bindMenuModel(void *, MissionModel *, void *);

#define LOAD_MODEL(indices, textures, models) \
    if (indices[id] == -1) return -1; \
    if (textures[id] == -1) return 0; \
    if (!unpackSelectionChunk(gSelectionTextures[textures[id]], buffer, limit)) return 0; \
    uploadSelectionTextures(&buffer, 1); \
    linkMissionModels(gSelectionMeshes[indices[id]], &models[id]); \
    gSelectionModelEnd = processMissionModels(1, &models[id], gSelectionModelStorage); \
    bindMenuModel(gSelectionModelRoot, &models[id], gSelectionModelView); \
    return 1

int loadSelectionModel(int id, int mode, unsigned limit) {
    u8 *buffer = gSelectionTextureBuffer;
    gSelectionPadLock = 1;
    switch (mode) {
    case 0: LOAD_MODEL(gSelectionModelIds, gSelectionTextureIds, gSelectionPlaneModels);
    case 1: LOAD_MODEL(gSelectionAltModelIds, gSelectionAltTextureIds, gSelectionAltPlaneModels);
    }
    return 0;
}
