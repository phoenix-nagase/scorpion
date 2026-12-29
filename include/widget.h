#ifndef WIDGET_H
#define WIDGET_H

typedef struct {
    short x, y;
    int rotation;
    short scaleX, scaleY;
} MenuTransform;

typedef struct {
    int unknown[8];
    MenuTransform current;
    MenuTransform delta;
} MenuGraphic;

typedef struct {
    unsigned char unknown[6];
    unsigned char enabled;
    unsigned char padding[13];
    int mode;
    int ticks;
    int x;
    int y;
    int scaleX;
    int scaleY;
    int rotation;
    int unknown30;
    MenuGraphic *graphic;
} SelectionWidget;

extern SelectionWidget *gSelectionWidgets[32];

#endif
