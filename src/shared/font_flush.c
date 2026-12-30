#include "types.h"

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y, w, h;
} FontTile;

typedef struct {
    u32 tag, color;
    s16 x, y;
    u8 u, v;
    u16 clut;
} FontGlyph;

typedef struct {
    FontTile tile;
    u32 mode[3];
    int capacity;
    FontGlyph *glyphs;
    u8 *text;
    int length;
} FontWindow;

extern FontWindow gDebugFontWindows[];
extern int gDebugFontCount, gDebugFontDefault;
void TermPrim(void *);
void AddPrim(u32 *, void *);
void DrawOTag(u32 *);

u32 *flushDebugFont(int id) {
    FontWindow *window;
    u32 *mode;
    u8 *text;
    FontGlyph *glyph;
    int x, y, bottom, count;
    register int right __asm__("$23"); /* FAKE(asm): keep the horizontal limit in s7 */
    register int newline __asm__("$18"); /* FAKE(asm): retain the line break flag in s2 */
    int c;

    if (id < 0 || id >= gDebugFontCount) {
        id = gDebugFontDefault;
        if (!gDebugFontWindows[id].text)
            return 0;
    }
    window = &gDebugFontWindows[id];
    mode = window->mode;
    text = window->text;
    glyph = window->glyphs;
    count = window->capacity;
    x = window->tile.x;
    y = window->tile.y;
    {
        register int width __asm__("$2") = window->tile.w; /* FAKE(asm): read the width through v0 */
        right = x + width;
    }
    bottom = y + window->tile.h;
    TermPrim(mode);
    while (*text && count) {
        newline = 0;
        switch (*text) {
        case '\n':
            newline = 1;
            goto next; /* FAKE(goto): bypass the horizontal limit check */
        case '\t':
            x += 32;
            break;
        default:
            if (*text >= 'a' && *text <= 'z')
                c = *text - 64;
            else
                c = *text - 32;
            {
                int u = c % 16 * 8;
                register int v __asm__("$2") = c / 16 * 8; /* FAKE(asm): finish the UV pair with v0 */
                glyph->u = u;
                glyph->v = v;
            }
            glyph->x = x;
            glyph->y = y;
            AddPrim(mode, glyph);
            /* fall through */
        case ' ':
            x += 8;
            break;
        }
        if (x >= right)
            newline = 1;
next:
        if (newline) {
            y += 8;
            x = window->tile.x;
            if (y >= bottom)
                break;
        }
        glyph++;
        text++;
        count--;
    }
    if (window->tile.code)
        AddPrim(mode, &window->tile);
    DrawOTag(mode);
    window->length = 0;
    *window->text = 0;
    return mode;
}
