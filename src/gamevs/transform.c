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

void initTransform(Transform *tr, void *parent) {
    Vector translation;
    ShortVector rotation;

    translation.x = translation.y = translation.z = 0;
    rotation.x = rotation.y = rotation.z = 0;
    buildObjectRotation(&rotation, &tr->matrix);
    TransMatrix(&tr->matrix, &translation);
    tr->coordinate = &tr->flag;
    tr->parent = parent;
    tr->next = 0;
    tr->field54.x = tr->field54.y = tr->field54.z = 0;
    tr->delta.x = tr->delta.y = tr->delta.z = 0;
    tr->field44.x = tr->field44.y = tr->field44.z = 0;
    tr->rot.x = tr->rot.y = tr->rot.z = 0;
    tr->pos.x = tr->pos.y = tr->pos.z = 0;
    tr->origin.x = tr->origin.y = tr->origin.z = 0;
    tr->flags = 0;
    tr->fieldC0 = 0;
}
