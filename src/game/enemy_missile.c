#include "types.h"

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
typedef struct {
    int type, distance, index, parent, field10, field14, target;
    u8 pad1C[8];
    int model, frame, field2C, active, enabled;
    u8 pad38[8];
    int source, field44;
    int x, y, z, field54, speed, pitch, yaw, roll;
    u8 pad68[0x14];
    Vector velocity;
    u8 pad8C[0xB4];
    int sourceModel;
    u8 pad144[0x58];
} LaunchedMissile;
typedef struct {
    int type, distance, index, target;
    u8 pad10[0x10];
    int count, model;
    u8 pad28[0x20];
    int x, y, z, field54, speed, pitch, yaw, roll;
    u8 pad68[0xBC];
    int ammo, field128, field12C, rate;
} MissileSource;

extern Matrix gDropMatrix, gVelocityMatrix;
extern LaunchedMissile gObjects[];
extern void SetTransMatrix(Matrix *), gsLoadRotation(Matrix *), RotTrans(ShortVector *, Vector *, int *);
extern Matrix *buildObjectRotation(ShortVector *, Matrix *);
extern int findFreeObject(void);

#define SHOT (*(LaunchedMissile *)((char *)gObjects + offset))

void launchEnemyMissile(MissileSource *input) {
    ShortVector rot;
    int flag;
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    MissileSource *obj = input;
    int slot;
    register int value __asm__("$2"); /* FAKE(asm): reserve the original temporary register. */
    register int temp __asm__("$3"); /* FAKE(asm): reserve the original temporary register. */
    register int angles __asm__("$3"); /* FAKE(asm): reserve the original temporary register. */
    register int delta __asm__("$5"); /* FAKE(asm): reserve the original temporary register. */
    register Matrix *m __asm__("$5"); /* FAKE(asm): reserve the original temporary register. */
    register ShortVector *v __asm__("$4"); /* FAKE(asm): reserve the original temporary register. */

    register int enabled __asm__("$19"); /* FAKE(asm): reserve the original temporary register. */
    slot = findFreeObject();
    if (slot < 0)
        return;
    SetTransMatrix(&gDropMatrix);
    enabled = 1;
    value = slot * 103;
    offset = value << 2;
    SHOT.active = 16;
    SHOT.enabled = enabled;
    SHOT.x = obj->x;
    SHOT.y = obj->y;
    SHOT.z = obj->z;
    SHOT.pitch = obj->pitch;
    SHOT.yaw = obj->yaw;
    SHOT.roll = obj->roll;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = SHOT.pitch;
    angles = 360;
    __asm__("" : "=r"(angles) : "0"(angles)); /* FAKE(asm): preserve load and argument order */
    rot.x = value / angles;
    rot.y = SHOT.yaw / angles;
    value = SHOT.roll / angles;
    m = &gVelocityMatrix;
    v = &rot;
    __asm__("" : "=r"(m), "=r"(v) : "0"(m), "1"(v)); /* FAKE(asm): preserve load and argument order */
    rot.z = value;
    buildObjectRotation(v, m);
    gsLoadRotation(&gVelocityMatrix);
    rot.x = 0x3C00;
    rot.y = 0;
    rot.z = 0;
    delta = (int)&gObjects[0].velocity;
    RotTrans(&rot, (Vector *)(offset + delta), &flag);
    value = SHOT.velocity.x;
    temp = SHOT.x;
    SHOT.x = (value << 4) + temp;
    value = SHOT.velocity.y;
    temp = SHOT.y;
    SHOT.y = (value << 4) + temp;
    value = SHOT.velocity.z;
    temp = SHOT.z;
    SHOT.z = (value << 4) + temp;
    SHOT.speed = obj->speed + 0x3000;
    SHOT.parent = obj->index;
    SHOT.source = obj->type;
    SHOT.type = 2;
    SHOT.model = 31;
    if (obj->model > 32)
        SHOT.sourceModel = enabled;
    else {
        value = slot * 13;
        value <<= 3;
        temp = obj->model;
        value = (value - slot) * 4;
        (*(LaunchedMissile *)((char *)gObjects + value)).sourceModel = temp;
    }
    value = slot * 13;
    value <<= 3;
    temp = obj->target;
    value = (value - slot) * 4;
    (*(LaunchedMissile *)((char *)gObjects + value)).target = temp;
    obj->count++;
}
