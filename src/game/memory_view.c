#include "types.h"

extern int gDebugBlink;
extern u16 gMemoryWidths[2], gMemoryPanel;
extern int gMemoryPages[2], gMemoryAddresses[2];
extern short gMemoryRows[2], gMemoryColumns[2];
extern char gMemoryCursor[], gInvalidAddressLabel[];
extern u16 gDebugRepeat, gDebugLastButtons, gDebugPressed[2], gDebugHeld[2];
extern int drawDebugText(int, int, char *);
extern int drawHex(int, int, int, int);
extern void drawColumnLabels(int, int, int, int, int);
extern void drawMemoryRows(int, int, int, int, int);

void updateMemoryView(void) {
    int widths[3] = { 1, 2, 4 };
    int steps[8] = { 0, 0x10000000, 0x1000000, 0x100000, 0x10000, 0x1000, 0x100, 0x10 };
    volatile int pad[2]; /* FAKE(pad): preserve frame size after the digit-step tables */
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int index __asm__("$4");
    register int offset __asm__("$5");
    register int pos __asm__("$6");
    register int *table __asm__("$7");
    register int buttons __asm__("$8");
    register u16 *mode __asm__("$4");
    register short *row __asm__("$4");
    register short *column __asm__("$3");
    register int *address __asm__("$3");
    register int *cursor __asm__("$4");
    register int *location __asm__("$5");
    register int *base __asm__("$6");
    register char *label __asm__("$6");
    register u16 *formats __asm__("$16");
    register int *addresses __asm__("$17");
    register int *page __asm__("$2");

    if (gDebugRepeat > 20) {
        buttons = gDebugLastButtons;
        gDebugRepeat = 20;
    } else {
        buttons = gDebugPressed[1];
    }
    index = gDebugHeld[1];
    if (index == gDebugLastButtons) {
        value = index != 0;
        temp = gDebugRepeat;
        gDebugRepeat = value + temp;
    } else {
        gDebugRepeat = 0;
        gDebugLastButtons = buttons;
    }
    if (buttons & 0x100) {
        value = gMemoryPanel + 1;
        temp = (unsigned)value >> 1;
        temp = value - (temp << 1);
        gMemoryPanel = temp;
    }
    if (buttons & 4) {
        temp = 3;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        mode = &gMemoryWidths[0];
        __asm__("" : "=r"(mode) : "0"(mode)); /* FAKE(asm): preserve load and argument order */
        value = *mode + 1;
        temp = value % temp;
        *mode = temp;
    }
    if (buttons & 1) {
        temp = 3;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        mode = &gMemoryWidths[1];
        __asm__("" : "=r"(mode) : "0"(mode)); /* FAKE(asm): preserve load and argument order */
        value = *mode + 1;
        temp = value % temp;
        *mode = temp;
    }
    if (buttons & 8) {
        temp = gMemoryPanel;
        cursor = gMemoryAddresses;
        temp <<= 2;
        cursor = (int *)(temp + (int)cursor);
        *cursor -= 8;
        address = (int *)(temp + (int)gMemoryPages);
        *address -= 8;
    }
    if (buttons & 2) {
        temp = gMemoryPanel;
        cursor = gMemoryAddresses;
        temp <<= 2;
        cursor = (int *)(temp + (int)cursor);
        *cursor += 8;
        address = (int *)(temp + (int)gMemoryPages);
        *address += 8;
    }
    if (buttons & 0x1000) {
        index = gMemoryPanel;
        address = gMemoryAddresses;
        offset = index << 2;
        address = (int *)(offset + (int)address);
        value = *address;
        index <<= 1;
        *address = value - 8;
        row = (short *)(index + (int)gMemoryRows);
        value = *(u16 *)row;
        value -= 1;
        *row = value;
        if ((short)value < 0) {
            address = gMemoryPages;
            address = (int *)(offset + (int)address);
            __asm__("" : "=r"(address) : "0"(address)); /* FAKE(asm): preserve load and argument order */
            *address -= 8;
            *row = 0;
        }
    }
    if (buttons & 0x4000) {
        index = gMemoryPanel;
        address = gMemoryAddresses;
        offset = index << 2;
        address = (int *)(offset + (int)address);
        value = *address;
        index <<= 1;
        *address = value + 8;
        row = (short *)(index + (int)gMemoryRows);
        value = *(u16 *)row;
        value += 1;
        *row = value;
        if ((short)value > 3) {
            page = (int *)(offset + (int)gMemoryPages);
            __asm__("" : "=r"(page) : "0"(page)); /* FAKE(asm): preserve load and argument order */
            *page += 8;
            *row = 3;
        }
    }
    if (buttons & 0x10) {
        switch (gMemoryColumns[gMemoryPanel]) {
        case 0:
            index = gMemoryPanel;
            address = gMemoryAddresses;
            offset = index << 2;
            address = (int *)(offset + (int)address);
            value = *address;
            index <<= 1;
            *address = value - 8;
            row = (short *)(index + (int)gMemoryRows);
            value = *(u16 *)row;
            value -= 1;
            *row = value;
            if ((short)value < 0) {
                address = gMemoryPages;
                address = (int *)(offset + (int)address);
                __asm__("" : "=r"(address) : "0"(address)); /* FAKE(asm): preserve load and argument order */
                *address -= 8;
                *row = 0;
            }
            break;
        case 8:
            table = widths;
            location = gMemoryAddresses;
            index = gMemoryPanel;
            value = (int)gMemoryWidths;
            pos = index << 2;
            index <<= 1;
            mode = (u16 *)(index + value);
            temp = *mode;
            location = (int *)(pos + (int)location);
            value = *location;
            temp = table[temp];
            *location = value + temp;
            base = (int *)(pos + (int)gMemoryPages);
            value = *mode;
            temp = *base;
            value = table[value];
            temp = temp + value;
            *base = temp;
            break;
        default:
            table = widths;
            location = gMemoryAddresses;
            index = gMemoryPanel;
            value = (int)gMemoryColumns;
            pos = index << 2;
            index <<= 1;
            row = (short *)(index + value);
            temp = *row;
            location = (int *)(pos + (int)location);
            value = *location;
            temp = steps[temp];
            *location = value + temp;
            base = (int *)(pos + (int)gMemoryPages);
            value = *row;
            temp = *base;
            value = steps[value];
            temp = temp + value;
            *base = temp;
            break;
        }
    }
    if (buttons & 0x40) {
        switch (gMemoryColumns[gMemoryPanel]) {
        case 0:
            index = gMemoryPanel;
            address = gMemoryAddresses;
            offset = index << 2;
            address = (int *)(offset + (int)address);
            value = *address;
            index <<= 1;
            *address = value + 8;
            row = (short *)(index + (int)gMemoryRows);
            value = *(u16 *)row;
            value += 1;
            *row = value;
            if ((short)value > 3) {
                page = (int *)(offset + (int)gMemoryPages);
                __asm__("" : "=r"(page) : "0"(page)); /* FAKE(asm): preserve load and argument order */
                *page += 8;
                *row = 3;
            }
            break;
        case 8:
            table = widths;
            location = gMemoryAddresses;
            index = gMemoryPanel;
            value = (int)gMemoryWidths;
            pos = index << 2;
            index <<= 1;
            mode = (u16 *)(index + value);
            temp = *mode;
            location = (int *)(pos + (int)location);
            value = *location;
            temp = table[temp];
            *location = value - temp;
            base = (int *)(pos + (int)gMemoryPages);
            value = *mode;
            temp = *base;
            value = table[value];
            temp = temp - value;
            *base = temp;
            break;
        default:
            table = widths;
            location = gMemoryAddresses;
            index = gMemoryPanel;
            value = (int)gMemoryColumns;
            pos = index << 2;
            index <<= 1;
            row = (short *)(index + value);
            temp = *row;
            location = (int *)(pos + (int)location);
            value = *location;
            temp = steps[temp];
            *location = value - temp;
            base = (int *)(pos + (int)gMemoryPages);
            value = *row;
            temp = *base;
            value = steps[value];
            temp = temp - value;
            *base = temp;
            break;
        }
    }
    if (buttons & 0x8000) {
        value = gMemoryPanel;
        column = gMemoryColumns;
        column = (short *)((value << 1) + (int)column);
        if (--*column < 0) *column = 0;
    }
    value = buttons & 0x2000;
    if (value) {
        value = gMemoryPanel;
        column = gMemoryColumns;
        column = (short *)((value << 1) + (int)column);
        if (++*column > 8) *column = 8;
    }
    temp = gMemoryPages[gMemoryPanel];
    value = 0x80000000;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    temp += value;
    value = 0x7FFFE0;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)temp > (unsigned)value) {
        drawDebugText(8, 104, gInvalidAddressLabel);
        value = gMemoryPanel;
        index = 152;
        __asm__("" : "=r"(index) : "0"(index)); /* FAKE(asm): preserve load and argument order */
        pos = gMemoryAddresses[value];
        drawHex(index, 104, pos, 8);
        return;
    }
    if (gMemoryPanel == 0) {
        if (gDebugBlink & 1) {
            offset = gMemoryRows[0];
            index = gMemoryColumns[0];
            label = gMemoryCursor;
            __asm__("" : "=r"(label) : "0"(label)); /* FAKE(asm): preserve load and argument order */
            offset += 14;
            drawDebugText(index << 3, offset << 3, label);
        }
        offset = gMemoryRows[1];
        index = gMemoryColumns[1];
        label = gMemoryCursor;
        __asm__("" : "=r"(label) : "0"(label)); /* FAKE(asm): preserve load and argument order */
        offset += 20;
        drawDebugText(index << 3, offset << 3, label);
    } else {
        if (gDebugBlink & 1) {
            offset = gMemoryRows[1];
            index = gMemoryColumns[1];
            label = gMemoryCursor;
            __asm__("" : "=r"(label) : "0"(label)); /* FAKE(asm): preserve load and argument order */
            offset += 20;
            drawDebugText(index << 3, offset << 3, label);
        }
        offset = gMemoryRows[0];
        index = gMemoryColumns[0];
        label = gMemoryCursor;
        __asm__("" : "=r"(label) : "0"(label)); /* FAKE(asm): preserve load and argument order */
        offset += 14;
        drawDebugText(index << 3, offset << 3, label);
    }
    formats = gMemoryWidths;
    __asm__("" : "=r"(formats) : "0"(formats)); /* FAKE(asm): preserve load and argument order */
    offset = formats[0];
    addresses = gMemoryAddresses;
    __asm__("" : "=r"(addresses) : "0"(addresses)); /* FAKE(asm): preserve load and argument order */
    drawColumnLabels(addresses[0], offset, 4, 8, 104);
    drawColumnLabels(addresses[1], formats[1], 4, 8, 152);
    offset = formats[0];
    addresses = gMemoryPages;
    __asm__("" : "=r"(addresses) : "0"(addresses)); /* FAKE(asm): preserve load and argument order */
    drawMemoryRows(addresses[0], offset, 4, 8, 112);
    drawMemoryRows(addresses[1], formats[1], 4, 8, 160);
}
