#include "types.h"

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
typedef struct { Matrix matrix; void *parent; } View;

extern View gCameraView;
extern int gViewMode;
extern void GsSetProjection(int);
extern Matrix *buildViewRotation(ShortVector *, Matrix *);
extern Matrix *TransMatrix(Matrix *, Vector *);
extern void GsSetView2(View *);
extern void setViewScale(int);
extern void setViewOffset(int);

extern int gVersusSelections[], gPreviousChoices[];
extern u8 gPlayerFlights[], gEffects[], D_8008659C[];
extern void *gAimTable, *gVersusView;
extern Matrix gVelocityMatrix;
extern u16 gVsSelectionFrames[][4];
extern u8 vsFrameBytes[] __asm__("gVsSelectionFrames"); /* FAKE(asm): preserve byte-sized frame indexing */
Matrix *buildObjectRotation(ShortVector *, Matrix *);
void gsGetWorldTransform(void *, Matrix *);
void gsTransformLight(Matrix *);
void gsGetScreenTransform(void *, Matrix *);
void gsSetTransform(Matrix *);
void GsSortObject4(void *, void *, int, void *);
void gsSortRotatedSprite(void *, void *, int);

#define FIELD(type, off) (*(type *)(gEffects + offset + (off)))

void drawSelectionModels(void) {
    ShortVector rot;
    Vector pos;
    int padding[6]; /* FAKE(pad): preserve local work area */
    register u8 *pilot __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register void *ptr __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int offset __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int i __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register ShortVector *angles __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register Matrix *output __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int layer __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register void *table __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register void *sprite __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register void **parent __asm__("$4"); /* FAKE(asm): preserve register allocation */

    rot.x = 256;
    rot.z = 0;
    rot.y = 0;
    pos.y = 256;
    pos.z = 0;
    pos.x = 0;
    buildViewRotation(&rot, &gCameraView.matrix);
    ptr = &pos;
    TransMatrix(&gCameraView.matrix, ptr);
    parent = &gVersusView;
    __asm__("" : "=r"(parent) : "0"(parent)); /* FAKE(asm): preserve load and argument order */
    *parent = 0;
    GsSetView2((View *)((char *)parent - 32));
    if (gPreviousChoices[0] == gVersusSelections[0]) {
        angles = &rot;
        __asm__("" : "=r"(angles) : "0"(angles)); /* FAKE(asm): preserve load and argument order */
        pilot = gPlayerFlights + 92;
        __asm__("" : "=r"(pilot) : "0"(pilot)); /* FAKE(asm): preserve load and argument order */
        rot.x = *(u16 *)(pilot + 0);
        rot.y = *(u16 *)(pilot + 4);
        value = *(u16 *)(pilot + 8);
        output = (Matrix *)(pilot + 0x54);
        rot.z = value;
        pos.x = -300;
        pos.y = -128;
        pos.z = 864;
        buildObjectRotation(angles, output);
        __asm__("" : "=r"(pilot) : "0"(pilot)); /* FAKE(asm): preserve load and argument order */
        TransMatrix((Matrix *)(pilot + 0x54), ptr);
        ptr = pilot + 0x50;
        *(int *)(pilot + 0x50) = 0;
        gsGetWorldTransform(ptr, &gVelocityMatrix);
        gsTransformLight(&gVelocityMatrix);
        gsGetScreenTransform(ptr, &gVelocityMatrix);
        gsSetTransform(&gVelocityMatrix);
        GsSortObject4(pilot + 0xA0, gAimTable, 3, (void *)0x1F800000);
    }
    offset = gPreviousChoices[1];
    value = gVersusSelections[1];
    i = 0;
    if (offset == value) {
        pilot = gPlayerFlights + 1060;
        __asm__("" : "=r"(pilot) : "0"(pilot)); /* FAKE(asm): preserve load and argument order */
        rot.x = *(u16 *)(pilot + 0);
        rot.y = *(u16 *)(pilot + 4);
        value = *(u16 *)(pilot + 8);
        angles = &rot;
        __asm__("" : "=r"(angles) : "0"(angles)); /* FAKE(asm): preserve load and argument order */
        output = (Matrix *)(pilot + 0x54);
        rot.z = value;
        pos.x = 300;
        pos.y = -128;
        pos.z = 864;
        buildObjectRotation(angles, output);
        __asm__("" : "=r"(pilot) : "0"(pilot)); /* FAKE(asm): preserve load and argument order */
        TransMatrix((Matrix *)(pilot + 0x54), &pos);
        ptr = pilot + 0x50;
        *(int *)(pilot + 0x50) = 0;
        gsGetWorldTransform(ptr, &gVelocityMatrix);
        gsTransformLight(&gVelocityMatrix);
        gsGetScreenTransform(ptr, &gVelocityMatrix);
        gsSetTransform(&gVelocityMatrix);
        GsSortObject4(pilot + 0xA0, gAimTable, 3, (void *)0x1F800000);
        i = 0;

    }
    do {
        __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
        value = i * 41;
        offset = value << 2;
        value = FIELD(int, 0x30);
        i++;
        if (!value || !FIELD(int, 0x38))
            continue;
        FIELD(u16, 0x4C) = FIELD(u16, 0x6C) - 320;
        FIELD(u16, 0x4E) = FIELD(u16, 0x70) - 240;
        value = FIELD(int, 0x38) - 1;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        FIELD(u8, 0x56) = vsFrameBytes[(value << 3) + 0];
        value = FIELD(int, 0x38) - 1;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        FIELD(u8, 0x57) = vsFrameBytes[(value << 3) + 2];
        FIELD(u16, 0x50) = gVsSelectionFrames[FIELD(int, 0x38) - 1][2];
        value = FIELD(int, 0x38);
        layer = FIELD(int, 0x34);
        table = gAimTable;
        value = gVsSelectionFrames[value - 1][3];
        sprite = D_8008659C;
        FIELD(u16, 0x52) = value;
        gsSortRotatedSprite((void *)(offset + (int)sprite), table, layer);
    } while (i < 64);
}
