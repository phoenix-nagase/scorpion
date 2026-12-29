#include "title_object.h"

extern TitleLine gTitleLinesB[];

void initTitleLinesB(MenuObject *obj, MenuObject *parent, const int *code) {
    int i;
    obj->flags = 1;
    obj->mode = 8;
    INIT_TITLE_SCRIPT(obj, parent, code);
    obj->count = 14;
    obj->parts = gTitleLinesB;
    for (i = 0; i < 14; i++) {
        gTitleLinesB[i].attr = 0;
        gTitleLinesB[i].r = 255;
        gTitleLinesB[i].g = 255;
        gTitleLinesB[i].b = 0;
    }
    gTitleLinesB[0].x0 = 302;
    gTitleLinesB[0].y0 = 218;
    gTitleLinesB[0].x1 = 363;
    gTitleLinesB[0].y1 = 180;
    gTitleLinesB[1].x0 = 302;
    gTitleLinesB[1].y0 = 172;
    gTitleLinesB[1].x1 = 353;
    gTitleLinesB[1].y1 = 172;
    gTitleLinesB[2].x0 = 302;
    gTitleLinesB[2].y0 = 127;
    gTitleLinesB[2].x1 = 362;
    gTitleLinesB[2].y1 = 161;
    gTitleLinesB[3].x0 = 382;
    gTitleLinesB[3].y0 = 100;
    gTitleLinesB[3].x1 = 373;
    gTitleLinesB[3].y1 = 171;
    gTitleLinesB[4].x0 = 437;
    gTitleLinesB[4].y0 = 100;
    gTitleLinesB[4].x1 = 443;
    gTitleLinesB[4].y1 = 171;
    gTitleLinesB[5].x0 = 514;
    gTitleLinesB[5].y0 = 122;
    gTitleLinesB[5].x1 = 458;
    gTitleLinesB[5].y1 = 156;
    gTitleLinesB[6].x0 = 514;
    gTitleLinesB[6].y0 = 168;
    gTitleLinesB[6].x1 = 472;
    gTitleLinesB[6].y1 = 171;
    gTitleLinesB[7].x0 = 514;
    gTitleLinesB[7].y0 = 230;
    gTitleLinesB[7].x1 = 458;
    gTitleLinesB[7].y1 = 186;
    gTitleLinesB[8].x0 = 386;
    gTitleLinesB[8].y0 = 256;
    gTitleLinesB[8].x1 = 400;
    gTitleLinesB[8].y1 = 184;
    gTitleLinesB[9].x0 = 489;
    gTitleLinesB[9].y0 = 404;
    gTitleLinesB[9].x1 = 458;
    gTitleLinesB[9].y1 = 374;
    gTitleLinesB[10].x0 = 328;
    gTitleLinesB[10].y0 = 404;
    gTitleLinesB[10].x1 = 357;
    gTitleLinesB[10].y1 = 375;
    gTitleLinesB[11].x0 = 489;
    gTitleLinesB[11].y0 = 323;
    gTitleLinesB[11].x1 = 458;
    gTitleLinesB[11].y1 = 356;
    gTitleLinesB[12].x0 = 328;
    gTitleLinesB[12].y0 = 323;
    gTitleLinesB[12].x1 = 357;
    gTitleLinesB[12].y1 = 356;
    gTitleLinesB[13].x0 = 444;
    gTitleLinesB[13].y0 = 228;
    gTitleLinesB[13].x1 = 420;
    gTitleLinesB[13].y1 = 184;
}
