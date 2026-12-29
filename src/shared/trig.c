#include "types.h"

extern int gCordicAngles[];

void cordicSinCos(int angle, int *sine, int *cosine) {
    int x[8], y[8], z[8], i;

    x[0] = 2487;
    y[0] = 0;
    z[0] = angle;
    for (i = 0; i < 6; i++) {
        if (z[i] >= 0) {
            x[i+1] = x[i] - (y[i] >> i);
            y[i+1] = y[i] + (x[i] >> i);
            z[i+1] = z[i] - gCordicAngles[i];
        } else {
            x[i+1] = x[i] + (y[i] >> i);
            y[i+1] = y[i] - (x[i] >> i);
            z[i+1] = z[i] + gCordicAngles[i];
        }
    }
    *cosine = x[6] - ((z[6] * y[6]) >> 12);
    *sine = y[6] + ((z[6] * x[6]) >> 12);
}

inline int quadrantSine(int angle) {
    int s, c;
    if (angle >= 0 && angle < 1024) {
        cordicSinCos(angle, &s, &c);
        return s;
    } else if (angle >= 1024 && angle < 2048) {
        cordicSinCos(2047 - angle, &s, &c);
        return s;
    } else if (angle >= 2048 && angle < 3072) {
        cordicSinCos(angle - 2048, &s, &c);
        return -s;
    } else if (angle >= 3072 && angle < 4096) {
        cordicSinCos(4095 - angle, &s, &c);
        return -s;
    }
}

int rcos(int angle) {
    int s, c;
    if (angle < 0)
        angle = -angle;
    angle %= 4096;
    if (angle >= 0 && angle < 1024) {
        cordicSinCos(angle, &s, &c);
        return c;
    } else if (angle >= 1024 && angle < 2048) {
        cordicSinCos(2047 - angle, &s, &c);
        return -c;
    } else if (angle >= 2048 && angle < 3072) {
        cordicSinCos(angle - 2048, &s, &c);
        return -c;
    } else if (angle >= 3072 && angle < 4096) {
        cordicSinCos(4095 - angle, &s, &c);
        return c;
    }
}

int rsin(int angle) {
    if (angle < 0) {
        angle = -angle;
        angle %= 4096;
        return -quadrantSine(angle);
    }
    angle %= 4096;
    return quadrantSine(angle);
}
