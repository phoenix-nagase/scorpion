typedef struct {
    int x, y, z;
    unsigned char r, g, b, pad;
} SelectionLight;

extern SelectionLight gSelectionLights[3];
extern void gsSetParallelLight(int, SelectionLight *);
extern void scaleMissionColor(int, int, int);
extern void GsSetLightMode(int);

void setupSelectionLights(void) {
    gSelectionLights[0].x = 20;
    gSelectionLights[0].y = -100;
    gSelectionLights[0].z = -100;
    gSelectionLights[0].r = 208;
    gSelectionLights[0].g = 208;
    gSelectionLights[0].b = 208;
    gsSetParallelLight(0, &gSelectionLights[0]);

    gSelectionLights[1].x = 20;
    gSelectionLights[1].y = -50;
    gSelectionLights[1].z = 100;
    gSelectionLights[1].r = 128;
    gSelectionLights[1].g = 128;
    gSelectionLights[1].b = 128;
    gsSetParallelLight(1, &gSelectionLights[1]);

    gSelectionLights[2].x = -20;
    gSelectionLights[2].y = 20;
    gSelectionLights[2].z = -100;
    gSelectionLights[2].r = 96;
    gSelectionLights[2].g = 96;
    gSelectionLights[2].b = 96;
    gsSetParallelLight(2, &gSelectionLights[2]);
    scaleMissionColor(0, 0, 0);
    GsSetLightMode(0);
}
