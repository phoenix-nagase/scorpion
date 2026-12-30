int gGsFogEnabled;
extern char gGsInvalidLightMode[];
void bootPrintf(const char *, ...);

void GsSetLightMode(int mode) {
    switch (mode) {
    case 0:
        gGsFogEnabled = 0;
        break;
    case 1: gGsFogEnabled = mode; break;
    case 2: gGsFogEnabled = mode; break;
    case 3:
        gGsFogEnabled = mode;
        break;
    default:
        bootPrintf(gGsInvalidLightMode, mode);
    }
}
