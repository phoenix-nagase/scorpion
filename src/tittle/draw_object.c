#include "title_sprite.h"
#include "scene.h"

typedef struct { int flags, x, y; char *text; } TitleCaption;
typedef struct TitleRow {
    struct TitleRow *prev, *next;
    int state, index;
    GpuRect rect;
    TitleSprite sprite;
} TitleRow;
typedef struct { int fields[3], count; TitleRow *rows; } TitleList;

extern int gMenuScriptError, gTitleBuffer;
extern SelectionOT gTitleOT[];
extern void GsSortLine(TitleLine *, SelectionOT *, int);
extern short func_80032BF8(short, short, const char *);
extern void GsSortSprite(TitleSprite *, SelectionOT *, int);
extern void gsSortRotatedSprite(TitleSprite *, SelectionOT *, int);

void drawTitleObject(MenuObject *obj) {
    int i, index, y;
    int pad[6]; /* FAKE(pad): preserve the original frame */
    TitleLine *lines;
    TitleCaption *text;
    TitleCaption *caption;
    TitlePart *parts;
    TitleList *list;
    TitleRow *row;
    switch (obj->mode) {
    case 8:
        lines = obj->parts;
        for (i = 0; i < obj->count; i++)
            GsSortLine(&lines[i], &gTitleOT[gTitleBuffer], 1);
        break;
    case 6:
        text = obj->parts;
        i = 0;
        if (obj->count <= 0) break;
        for (;;) {
            if (text[i].flags & 4)
                func_80032BF8(obj->offsetX / 256 + text[i].x * 16,
                              obj->offsetY / 256 + text[i].y * 16, text[i].text);
            if (++i >= obj->count) return;
            __asm__(""); /* FAKE(asm): keep indexing in the jump delay slot */
        }
        break;
    case 7:
        caption = obj->parts;
        func_80032BF8(obj->offsetX / 256 + caption->x * 16,
                      obj->offsetY / 256 + caption->y * 16, caption->text);
        break;
    case 4:
        parts = obj->parts;
        i = 0;
        if (obj->count <= 0) break;
        for (;;) {
            parts[i].sprite.x = obj->offsetX / 256 + parts[i].x;
            parts[i].sprite.y = obj->offsetY / 256 + parts[i].y;
            parts[i].sprite.r = parts[i].sprite.g = parts[i].sprite.b = obj->value / 256;
            GsSortSprite(&parts[i].sprite, &gTitleOT[gTitleBuffer], 1);
            if (++i >= obj->count) return;
            __asm__(""); /* FAKE(asm): keep indexing in the jump delay slot */
        }
        break;
    case 2:
        parts = obj->parts;
        i = 0;
        if (obj->count <= 0) break;
        for (;;) {
            parts[i].sprite.x = obj->offsetX / 256 + parts[i].x + parts[i].sprite.mx;
            parts[i].sprite.y = obj->offsetY / 256 + parts[i].y + parts[i].sprite.my;
            if (obj->value >= 0)
                parts[i].sprite.r = parts[i].sprite.g = parts[i].sprite.b = obj->value / 256;
            if (obj->x >= 0) parts[i].sprite.scaleX = obj->x / 256;
            if (obj->y >= 0) parts[i].sprite.scaleY = obj->y / 256;
            gsSortRotatedSprite(&parts[i].sprite, &gTitleOT[gTitleBuffer], 1);
            if (++i >= obj->count) return;
            __asm__(""); /* FAKE(asm): keep indexing in the jump delay slot */
        }
        break;
    case 5:
        list = obj->parts;
        index = (obj->offsetY / -4096) % 17;
        if (index < 0) index += list->count;
        row = &list->rows[index];
        y = obj->offsetY / 256 % 16 - 16;
        for (i = 0; i < list->count; i++) {
            if (row->state == 1) {
                row->sprite.y = y;
                GsSortSprite(&row->sprite, &gTitleOT[gTitleBuffer], 0);
            }
            row = row->next;
            y += 16;
        }
        break;
    case 0:
        gMenuScriptError = 5;
        break;
    default:
        gMenuScriptError = 2;
        break;
    }
}
