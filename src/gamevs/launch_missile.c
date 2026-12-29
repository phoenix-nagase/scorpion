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
    int field140, field144, sourceModel;
    u8 pad14C[0x3C];
} VersusMissile;
typedef struct {
    int type, distance, index, target;
    u8 pad10[0x10];
    int count, model;
    u8 pad28[0x20];
    int x, y, z, field54, speed, pitch, yaw, roll;
    u8 pad68[0xCC];
    int ammo, field138, field13C, rate;
} VersusMissileSource;

extern Matrix gDropMatrix, gVelocityMatrix;
extern VersusMissile gObjects[];
extern void SetTransMatrix(Matrix *), gsLoadRotation(Matrix *), RotTrans(ShortVector *, Vector *, int *);
extern Matrix *buildObjectRotation(ShortVector *, Matrix *);
extern int findFreeObject(void);

#define CURRENT (*(VersusMissile *)((char *)gObjects + temp))
#define SHOT (*(VersusMissile *)((char *)gObjects + offset))

void launchMissile(VersusMissileSource *input) {
    ShortVector rot;
    int flag;
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register VersusMissileSource *obj __asm__("$17") = input;
    register int slot __asm__("$18");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int angles __asm__("$4");
    register int delta __asm__("$5");
    register Matrix *m __asm__("$5");
    register ShortVector *v __asm__("$4");

    __asm__("" : "=r"(obj) : "0"(obj)); /* FAKE(asm): preserve load and argument order */
    if (obj->count >= 2) return;
    obj->ammo ^= 1;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    obj->count++;
    slot = findFreeObject();
    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    if (slot < 0) return;
    SetTransMatrix(&gDropMatrix);
    value = (slot << 3) - slot;
    temp = ((value << 3) - value) << 3;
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
    value = obj->ammo & 1;
    v = &rot;
    if (value) rot.x = -0x3C00;
    rot.y = 0;
    rot.z = 0;
    value = (slot << 3) - slot;
    offset = ((value << 3) - value) << 3;
    delta = (int)&gObjects[0].velocity;
    RotTrans(v, (Vector *)(offset + delta), &flag);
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
    temp = (slot << 3) - slot;
    value = (temp << 3) - temp;
    temp = value << 3;
    CURRENT.parent = obj->index;
    CURRENT.model = obj->type;
    CURRENT.sourceModel = obj->model;
    value = obj->target;
    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    if (value < 0) {
        value = (slot << 3) - slot;
        temp = ((value << 3) - value) << 3;
        value = -1;
    }
    CURRENT.target = value;
}
