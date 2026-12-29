extern int *gMenuResources[];
extern int gStopTim0[];
extern int gStopTim1[];
extern int gStopTim2[];
extern int gStopTim3[];
extern int gStopTim4[];
extern int gStopTim5[];
extern int gStopTim6[];

void initStopResources(void) {
    gMenuResources[0] = gStopTim0;
    gMenuResources[1] = gStopTim1;
    gMenuResources[2] = gStopTim2;
    gMenuResources[3] = gStopTim3;
    gMenuResources[4] = gStopTim4;
    gMenuResources[5] = gStopTim5;
    gMenuResources[6] = gStopTim6;
}
