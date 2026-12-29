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
extern int gAmmoWarningTimer, gAmmoWarning;

#define CURRENT (*(LaunchedMissile *)((char *)gObjects + temp))
#define SHOT (*(LaunchedMissile *)((char *)gObjects + offset))

void launchMissile(MissileSource *input) {
    ShortVector rot;
    int flag;
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register MissileSource *obj __asm__("$17") = input;
    register int slot __asm__("$18");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int angles __asm__("$4");
    register int delta __asm__("$5");
    register Matrix *m __asm__("$5");
    register ShortVector *v __asm__("$4");

    __asm__("" : "=r"(obj) : "0"(obj)); /* FAKE(asm): preserve load and argument order */
    if (obj->ammo <= 0) {
        gAmmoWarningTimer = 30;
        gAmmoWarning = 2;
        return;
    }
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    if (obj->count >= 2) return;
    obj->ammo--;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    obj->count++;
    slot = findFreeObject();
    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    if (slot < 0) return;
    SetTransMatrix(&gDropMatrix);
    temp = slot * sizeof(LaunchedMissile);
    CURRENT.active = 16;
    CURRENT.enabled = 1;
    CURRENT.x = obj->x;
    CURRENT.y = obj->y;
    CURRENT.z = obj->z;
    CURRENT.pitch = obj->pitch;
    CURRENT.yaw = obj->yaw;
    CURRENT.roll = obj->roll;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = CURRENT.pitch;
    angles = 360;
    __asm__("" : "=r"(angles) : "0"(angles)); /* FAKE(asm): preserve load and argument order */
    rot.x = value / angles;
    rot.y = CURRENT.yaw / angles;
    value = CURRENT.roll / angles;
    m = &gVelocityMatrix;
    v = &rot;
    __asm__("" : "=r"(m), "=r"(v) : "0"(m), "1"(v)); /* FAKE(asm): preserve load and argument order */
    rot.z = value;
    buildObjectRotation(v, m);
    gsLoadRotation(&gVelocityMatrix);
    rot.x = 0x3C00;
    if (obj->ammo & 1) rot.x = -0x3C00;
    rot.y = 0;
    rot.z = 0;
    offset = slot * sizeof(LaunchedMissile);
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
    temp = obj->rate;
    value = 0xC000;
    if (temp < 0) temp += 255;
    temp >>= 8;
    SHOT.speed = temp + value;
    value = slot * 103;
    temp = value << 2;
    CURRENT.parent = obj->index;
    CURRENT.source = obj->type;
    CURRENT.type = 2;
    CURRENT.sourceModel = obj->model;
    CURRENT.model = 31;
    value = obj->target;
    if (value >= 0) {
        CURRENT.target = value;
    } else {
        gObjects[slot].target = -1;
    }
}
