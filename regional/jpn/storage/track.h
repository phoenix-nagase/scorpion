void fadeMenuTrack(void) {
    /* FAKE(asm): the channel pointer stays in v1 through each update. */
    register volatile u8 *v __asm__("$3");
    MIX_POINTER(v, gMenuCdMix0);
    if (*v) *v += 255;
    MIX_POINTER(v, gMenuCdMix0 + 1);
    if (*v) *v += 255;
    MIX_POINTER(v, gMenuCdMix0 + 2);
    if (*v) *v += 255;
    MIX_POINTER(v, gMenuCdMix0 + 3);
    if (*v) *v += 255;
}

int startMenuTrack(void) {
    /* FAKE(asm): retain the divisor, index and quotient across both divisions. */
    register int divisor __asm__("$2");
    register int track __asm__("$4") = *(u8 *)&gMenuCdIndex;
    register int tens __asm__("$3");
    MIX_POINTER(divisor, 10);
    tens = track / divisor;
    divisor = (unsigned)track % divisor;
    tens = (tens << 4) + divisor;
    gMenuCdStatus[1] = tens;
    return CdControlB(3, 0, 0);
}
