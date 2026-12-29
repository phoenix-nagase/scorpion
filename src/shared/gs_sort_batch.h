#include "types.h"

typedef struct {
    void *vertices;
    int vertexCount;
    void *normals;
    int normalCount;
    u8 *primitives;
    int primitiveCount;
} GsModel;

typedef struct {
    int bits;
    u32 *tags;
    int offset, point;
    u32 *top;
} OrderingTable;

typedef int (*GsRenderer)(u8 *, void *, u8 *, unsigned);
extern GsRenderer gGsRenderer;
extern u32 *gGsPacket;
extern int gGsFogEnabled;
extern int gGsRenderMode, gGsLightMode, gGsFogMode, gGsLightOff, gGsFlag7;
extern int gGsFlag8, gGsSubdivision, gGsBlendMode, gGsFlag30, gGsHidden;
int gsBatchTriangles(u8 *, void *, u8 *, unsigned);
int gsBatchFogTriangles(u8 *, void *, u8 *, unsigned);
int gsSingleTriangle(u8 *, void *, u8 *);
int gsSingleFogTriangle(u8 *, void *, u8 *);
