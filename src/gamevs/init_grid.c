#include "types.h"

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
typedef struct {
    Vector origin;
    int flags;
    Vector pos, rot, delta, field44, field54;
    int flag;
    Matrix matrix;
    u8 pad88[0x2C];
    void *parent, *coordinate, *next;
    int fieldC0;
} Transform;

extern Matrix *buildObjectRotation(ShortVector *, Matrix *);
extern Matrix *TransMatrix(Matrix *, Vector *);
extern Transform gGridTransforms[];
extern ShortVector gGridRotation;
typedef struct { unsigned count; char *items[1]; } GridModels;
extern GridModels *gGridModels;
extern void GsLinkObject4(void *, void *, int);

#define GRID (*(Transform *)((char *)gGridTransforms + offset))

void initGrid(void) {
    ShortVector rot = gGridRotation;
    Vector pos;
    int i;
    int index = 0;
    /* FAKE(asm): retain the two grid bases across calls */
    register Transform *base __asm__("$20");
    register Matrix *matrix __asm__("$19");
    __asm__("" : "=r"(i)); /* FAKE(asm): use the incoming saved register */
    pos.x = ((i & 7) << 13) - 0x4000;
    pos.y = 0;
    __asm__(""); /* FAKE(asm): preserve load and setup order */
    pos.z = ((i / 8) << 13) - 0x4000;
    i = 0;
    base = gGridTransforms;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): load the two bases independently */
    matrix = &gGridTransforms->matrix;
    for (; i < 200; i++, index++) {
        int group = (index << 3) - index;
        /* FAKE(asm): reuse the byte offset for the matrix argument */
        register int offset __asm__("$16") = ((group << 3) - group) << 2;
        Transform *tr = (Transform *)(offset + (long)base);
        GRID.pos.x = tr->pos.y = tr->pos.z = 0;
        GRID.origin.x = pos.x << 12;
        GRID.origin.y = pos.y << 12;
        GRID.origin.z = pos.z << 12;
        GRID.parent = (void *)64;
        buildObjectRotation(&rot, (Matrix *)(offset + (long)matrix));
        TransMatrix((Matrix *)(offset + (long)matrix), &pos);
    }
    for (i = 0; i < gGridModels->count - 4; i++) {
        char *object;
        __asm__(""); /* FAKE(asm): keep the index shift inside the loop */
        object = gGridModels->items[i];
        __asm__(""); /* FAKE(asm): preserve load and setup order */
        GsLinkObject4(object + 12, &gGridTransforms->parent, 0);
    }
}
