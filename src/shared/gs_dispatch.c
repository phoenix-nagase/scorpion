#include "types.h"

extern int gGsSubdivision, gGsLightOff, gGsLightMode, gGsFogMode, gGsFogEnabled;

#define GS_ARGS void *prims, void *vertices, void *normals, u8 *packet, int count, int shift, void *ot
#define GS_PARAMS prims, vertices, normals, packet, count, shift, ot
#define GS_FOG ((!gGsFogMode && gGsFogEnabled == 1) || (gGsFogMode == 1 && gGsLightMode == 1))

u8 *gsSubdivideUnlitF3(GS_ARGS, void *work);
u8 *gsSubdivideFogF3(GS_ARGS, void *work);
u8 *gsSubdivideF3(GS_ARGS, void *work);
u8 *gsUnlitF3(GS_ARGS);
u8 *gsFogF3(GS_ARGS);
u8 *gsLitF3(GS_ARGS);

u8 *gsDispatchF3(GS_ARGS, void *work) {
    volatile int pad[2]; /* FAKE(pad): retain the frame size of the flat-shaded variant */
    if (gGsSubdivision) {
        if (gGsLightOff == 1)
            return gsSubdivideUnlitF3(GS_PARAMS, work);
        if (GS_FOG)
            return gsSubdivideFogF3(GS_PARAMS, work);
        return gsSubdivideF3(GS_PARAMS, work);
    }
    if (gGsLightOff == 1)
        return gsUnlitF3(GS_PARAMS);
    if (GS_FOG)
        return gsFogF3(GS_PARAMS);
    return gsLitF3(GS_PARAMS);
}

u8 *gsSubdivideUnlitG3(GS_ARGS, void *work);
u8 *gsSubdivideFogG3(GS_ARGS, void *work);
u8 *gsSubdivideG3(GS_ARGS, void *work);
u8 *gsUnlitG3(GS_ARGS);
u8 *gsFogG3(GS_ARGS);
u8 *gsLitG3(GS_ARGS);

u8 *gsDispatchG3(GS_ARGS, void *work) {
    if (gGsSubdivision) {
        if (gGsLightOff == 1)
            return gsSubdivideUnlitG3(GS_PARAMS, work);
        if (GS_FOG)
            return gsSubdivideFogG3(GS_PARAMS, work);
        return gsSubdivideG3(GS_PARAMS, work);
    }
    if (gGsLightOff == 1)
        return gsUnlitG3(GS_PARAMS);
    if (GS_FOG)
        return gsFogG3(GS_PARAMS);
    return gsLitG3(GS_PARAMS);
}

u8 *gsSubdivideUnlitF4(GS_ARGS, void *work);
u8 *gsSubdivideFogF4(GS_ARGS, void *work);
u8 *gsSubdivideF4(GS_ARGS, void *work);
u8 *gsUnlitF4(GS_ARGS);
u8 *gsFogF4(GS_ARGS);
u8 *gsLitF4(GS_ARGS);

u8 *gsDispatchF4(GS_ARGS, void *work) {
    volatile int pad[2]; /* FAKE(pad): retain the frame size of the flat-shaded variant */
    if (gGsSubdivision) {
        if (gGsLightOff == 1)
            return gsSubdivideUnlitF4(GS_PARAMS, work);
        if (GS_FOG)
            return gsSubdivideFogF4(GS_PARAMS, work);
        return gsSubdivideF4(GS_PARAMS, work);
    }
    if (gGsLightOff == 1)
        return gsUnlitF4(GS_PARAMS);
    if (GS_FOG)
        return gsFogF4(GS_PARAMS);
    return gsLitF4(GS_PARAMS);
}

u8 *gsSubdivideUnlitG4(GS_ARGS, void *work);
u8 *gsSubdivideFogG4(GS_ARGS, void *work);
u8 *gsSubdivideG4(GS_ARGS, void *work);
u8 *gsUnlitG4(GS_ARGS);
u8 *gsFogG4(GS_ARGS);
u8 *gsLitG4(GS_ARGS);

u8 *gsDispatchG4(GS_ARGS, void *work) {
    if (gGsSubdivision) {
        if (gGsLightOff == 1)
            return gsSubdivideUnlitG4(GS_PARAMS, work);
        if (GS_FOG)
            return gsSubdivideFogG4(GS_PARAMS, work);
        return gsSubdivideG4(GS_PARAMS, work);
    }
    if (gGsLightOff == 1)
        return gsUnlitG4(GS_PARAMS);
    if (GS_FOG)
        return gsFogG4(GS_PARAMS);
    return gsLitG4(GS_PARAMS);
}

u8 *gsSubdivideUnlitFT3(GS_ARGS, void *work);
u8 *gsSubdivideFogFT3(GS_ARGS, void *work);
u8 *gsSubdivideFT3(GS_ARGS, void *work);
u8 *gsUnlitFT3(GS_ARGS);
u8 *gsFogFT3(GS_ARGS);
u8 *gsLitFT3(GS_ARGS);

u8 *gsDispatchFT3(GS_ARGS, void *work) {
    volatile int pad[2]; /* FAKE(pad): retain the frame size of the flat-shaded variant */
    if (gGsSubdivision) {
        if (gGsLightOff == 1)
            return gsSubdivideUnlitFT3(GS_PARAMS, work);
        if (GS_FOG)
            return gsSubdivideFogFT3(GS_PARAMS, work);
        return gsSubdivideFT3(GS_PARAMS, work);
    }
    if (gGsLightOff == 1)
        return gsUnlitFT3(GS_PARAMS);
    if (GS_FOG)
        return gsFogFT3(GS_PARAMS);
    return gsLitFT3(GS_PARAMS);
}

u8 *gsSubdivideUnlitGT3(GS_ARGS, void *work);
u8 *gsSubdivideFogGT3(GS_ARGS, void *work);
u8 *gsSubdivideGT3(GS_ARGS, void *work);
u8 *gsUnlitGT3(GS_ARGS);
u8 *gsFogGT3(GS_ARGS);
u8 *gsLitGT3(GS_ARGS);

u8 *gsDispatchGT3(GS_ARGS, void *work) {
    if (gGsSubdivision) {
        if (gGsLightOff == 1)
            return gsSubdivideUnlitGT3(GS_PARAMS, work);
        if (GS_FOG)
            return gsSubdivideFogGT3(GS_PARAMS, work);
        return gsSubdivideGT3(GS_PARAMS, work);
    }
    if (gGsLightOff == 1)
        return gsUnlitGT3(GS_PARAMS);
    if (GS_FOG)
        return gsFogGT3(GS_PARAMS);
    return gsLitGT3(GS_PARAMS);
}

u8 *gsSubdivideUnlitFT4(GS_ARGS, void *work);
u8 *gsSubdivideFogFT4(GS_ARGS, void *work);
u8 *gsSubdivideFT4(GS_ARGS, void *work);
u8 *gsUnlitFT4(GS_ARGS);
u8 *gsFogFT4(GS_ARGS);
u8 *gsLitFT4(GS_ARGS);

u8 *gsDispatchFT4(GS_ARGS, void *work) {
    volatile int pad[2]; /* FAKE(pad): retain the frame size of the flat-shaded variant */
    if (gGsSubdivision) {
        if (gGsLightOff == 1)
            return gsSubdivideUnlitFT4(GS_PARAMS, work);
        if (GS_FOG)
            return gsSubdivideFogFT4(GS_PARAMS, work);
        return gsSubdivideFT4(GS_PARAMS, work);
    }
    if (gGsLightOff == 1)
        return gsUnlitFT4(GS_PARAMS);
    if (GS_FOG)
        return gsFogFT4(GS_PARAMS);
    return gsLitFT4(GS_PARAMS);
}

u8 *gsSubdivideUnlitGT4(GS_ARGS, void *work);
u8 *gsSubdivideFogGT4(GS_ARGS, void *work);
u8 *gsSubdivideGT4(GS_ARGS, void *work);
u8 *gsUnlitGT4(GS_ARGS);
u8 *gsFogGT4(GS_ARGS);
u8 *gsLitGT4(GS_ARGS);

u8 *gsDispatchGT4(GS_ARGS, void *work) {
    if (gGsSubdivision) {
        if (gGsLightOff == 1)
            return gsSubdivideUnlitGT4(GS_PARAMS, work);
        if (GS_FOG)
            return gsSubdivideFogGT4(GS_PARAMS, work);
        return gsSubdivideGT4(GS_PARAMS, work);
    }
    if (gGsLightOff == 1)
        return gsUnlitGT4(GS_PARAMS);
    if (GS_FOG)
        return gsFogGT4(GS_PARAMS);
    return gsLitGT4(GS_PARAMS);
}
