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
extern u8 *gDebugFontDigits;
int debugFontStrlen(u8 *);

/* FAKE(expr): retain the stack cursor between conversions. */
#define NEXT_ARG() (*(*(unsigned *volatile *)&args)++)

/* The PSX calling convention saves the incoming argument words together.
 * A pointer in the first word selects the default font window. */
int printDebugFont(int id, ...) {
    u8 temp[512];
    unsigned *args;
    /* FAKE(asm): reserve s3 for the format pointer. */
    register u8 *format __asm__("$19");
    u8 *p;
    FontWindow *window;
    int width, len;
    int c;
    u8 zero;

    args = (unsigned *)&id + 1;
    if (id < 0 || id >= gDebugFontCount) {
        /* FAKE(asm): assign s3 only after selecting the default window. */
        __asm__ volatile("" : : : "$19");
        format = (u8 *)id;
        id = gDebugFontDefault;
        if (!gDebugFontWindows[id].text)
            return -1;
    } else {
        args = (unsigned *)&id + 2;
        format = (u8 *)*((unsigned *)&id + 1);
    }

    window = &gDebugFontWindows[id];
    if (window->length > window->capacity)
        return -1;
    while ((c = *format) != 0) {
        if (c == '%') {
            c = *++format;
            width = 0;
            /* FAKE(goto): the two percent cases share the literal path. */
            if (c != '%')
                goto convert;
        }
        {
            window->text[window->length++] = c;
            if (window->length <= window->capacity) {
                format++;
                continue;
            }
            return -1;
        }
convert:
        zero = c == '0';
        /* FAKE(goto): enter the width loop at the digit test. */
        goto digitTest;
        do {
            /* FAKE(asm): apply the ASCII offset before adding the digit. */
            register int digits __asm__("$2") = width * 10 - '0';
            __asm__("" : "=r"(digits) : "0"(digits));
            width = digits + c;
            c = *++format;
digitTest:
            ;
        } while ((unsigned)(c - '0') < 10);
        if (width <= 0)
            width = 1;
        p = temp + 512;
        switch (c) {
        case 'd': {
            unsigned value = NEXT_ARG();
            u8 sign = 0;
            if ((int)value < 0) {
                value = -value;
                sign = '-';
            }
            for (len = 0; !len || value; len++) {
                *--p = value % 10 + '0';
                value /= 10;
            }
            if (sign) {
                *--p = sign;
                len++;
            }
            break;
        }
        case 'x':
        case 'X': {
            unsigned value = NEXT_ARG();
            for (len = 0; !len || value; len++) {
                *--p = gDebugFontDigits[value % 16];
                value /= 16;
            }
            if (zero) {
                while (len < width) {
                    *--p = '0';
                    len++;
                }
            }
            break;
        }
        case 'c':
            *--p = NEXT_ARG();
            len = 1;
            break;
        case 's':
            p = (u8 *)NEXT_ARG();
            len = debugFontStrlen(p);
            break;
        }
        while (len < width) {
            window->text[window->length++] = ' ';
            if (window->length > window->capacity)
                return -1;
            width--;
        }
        while (len--) {
            window->text[window->length++] = *p++;
            if (window->length > window->capacity)
                return -1;
        }
        format++;
    }
    window->text[window->length] = 0;
    return window->length;
}
