#include "types.h"

typedef struct {
    s16 m[3][3];
    int t[3];
} GsAxisMatrix;

typedef struct {
    int direction[3];
    u8 red, green, blue;
} GsParallelLight;

extern GsAxisMatrix gGsLightTransform;
extern char gGsZeroLightWarning[];
void gsGetColorTransform(GsAxisMatrix *);
void gsSetColorTransform(GsAxisMatrix *);
int gsLengthRoot(int);
int bootPrintf(const char *, ...);

void gsSetParallelLight(int index, GsParallelLight *light) {
    GsAxisMatrix direction, color;
    int red = light->red;
    int green = light->green;
    int blue = light->blue;
    int length;

    direction = gGsLightTransform;
    gsGetColorTransform(&color);
    length = gsLengthRoot(light->direction[0] * light->direction[0] +
                          light->direction[1] * light->direction[1] +
                          light->direction[2] * light->direction[2]);
    if (length == 0) {
        bootPrintf(gGsZeroLightWarning);
        return;
    }
    switch (index) {
    case 0:
        direction.m[0][0] = (-light->direction[0] << 12) / length;
        direction.m[0][1] = (-light->direction[1] << 12) / length;
        direction.m[0][2] = (-light->direction[2] << 12) / length;
        color.m[0][0] = (red << 12) / 255;
        color.m[1][0] = (green << 12) / 255;
        color.m[2][0] = (blue << 12) / 255;
        break;
    case 1:
        direction.m[1][0] = (-light->direction[0] << 12) / length;
        direction.m[1][1] = (-light->direction[1] << 12) / length;
        direction.m[1][2] = (-light->direction[2] << 12) / length;
        color.m[0][1] = (red << 12) / 255;
        color.m[1][1] = (green << 12) / 255;
        color.m[2][1] = (blue << 12) / 255;
        break;
    case 2:
        direction.m[2][0] = (-light->direction[0] << 12) / length;
        direction.m[2][1] = (-light->direction[1] << 12) / length;
        direction.m[2][2] = (-light->direction[2] << 12) / length;
        color.m[0][2] = (red << 12) / 255;
        color.m[1][2] = (green << 12) / 255;
        color.m[2][2] = (blue << 12) / 255;
        break;
    }
    gGsLightTransform = direction;
    gsSetColorTransform(&color);
}
