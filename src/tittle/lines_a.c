#include "title_object.h"

extern TitleLine gTitleLinesA[];

void initTitleLinesA(MenuObject *obj, MenuObject *parent, const int *code) {
    int i;
    obj->flags = 1;
    obj->mode = 8;
    INIT_TITLE_SCRIPT(obj, parent, code);
    obj->count = 12;
    obj->parts = gTitleLinesA;
    for (i = 0; i < 12; i++) {
        gTitleLinesA[i].attr = 0;
        gTitleLinesA[i].r = 255;
        gTitleLinesA[i].g = 255;
        gTitleLinesA[i].b = 0;
        gTitleLinesA[i].x0 = 32 + 2 * i;
        gTitleLinesA[i].y0 = 0;
        gTitleLinesA[i].x1 = 32;
        gTitleLinesA[i].y1 = 479;
    }
    gTitleLinesA[0].x0 = 193;
    gTitleLinesA[0].y0 = 282;
    gTitleLinesA[0].x1 = 256;
    gTitleLinesA[0].y1 = 256;
    gTitleLinesA[1].x0 = 193;
    gTitleLinesA[1].y0 = 244;
    gTitleLinesA[1].x1 = 244;
    gTitleLinesA[1].y1 = 244;
    gTitleLinesA[2].x0 = 193;
    gTitleLinesA[2].y0 = 200;
    gTitleLinesA[2].x1 = 256;
    gTitleLinesA[2].y1 = 224;
    gTitleLinesA[3].x0 = 215;
    gTitleLinesA[3].y0 = 152;
    gTitleLinesA[3].x1 = 243;
    gTitleLinesA[3].y1 = 185;
    gTitleLinesA[4].x0 = 296;
    gTitleLinesA[4].y0 = 143;
    gTitleLinesA[4].x1 = 270;
    gTitleLinesA[4].y1 = 242;
    gTitleLinesA[5].x0 = 490;
    gTitleLinesA[5].y0 = 164;
    gTitleLinesA[5].x1 = 430;
    gTitleLinesA[5].y1 = 186;
    gTitleLinesA[6].x0 = 490;
    gTitleLinesA[6].y0 = 214;
    gTitleLinesA[6].x1 = 421;
    gTitleLinesA[6].y1 = 223;
    gTitleLinesA[7].x0 = 490;
    gTitleLinesA[7].y0 = 264;
    gTitleLinesA[7].x1 = 440;
    gTitleLinesA[7].y1 = 242;
    gTitleLinesA[8].x0 = 490;
    gTitleLinesA[8].y0 = 314;
    gTitleLinesA[8].x1 = 419;
    gTitleLinesA[8].y1 = 264;
    gTitleLinesA[9].x0 = 400;
    gTitleLinesA[9].y0 = 350;
    gTitleLinesA[9].x1 = 402;
    gTitleLinesA[9].y1 = 245;
    gTitleLinesA[10].x0 = 348;
    gTitleLinesA[10].y0 = 390;
    gTitleLinesA[10].x1 = 340;
    gTitleLinesA[10].y1 = 300;
    gTitleLinesA[11].x0 = 263;
    gTitleLinesA[11].y0 = 350;
    gTitleLinesA[11].x1 = 288;
    gTitleLinesA[11].y1 = 275;
}
