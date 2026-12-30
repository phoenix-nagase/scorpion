typedef struct {
    int pad00[11], *mesh, pad30[6], x, y, z, pad54[42], model;
} VsMesh;

extern int gTerrainView[], gTerrainViewY[], gTerrainViewZ[];
extern int **gOpponentModelPack, **gPlayerModelPack;
int abs(int);
int gsLengthRoot(int);
void GsLinkObject4(int *, int *, int);

int chooseVsMesh(VsMesh *in, int side) {
    register VsMesh *obj __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int index __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int y __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int part __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int x __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int z __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int **models __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int *mesh __asm__("$4"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    obj = in;
    index = side;
    __asm__("" : "=r"(index) : "0"(index) : "memory"); /* FAKE(asm): reload object fields */
    value = index * 7;
    tmp = value * 7;
    tmp <<= 2;
    part = obj->x;
    value = *(int *)((char *)gTerrainView + tmp);
    x = part - value;
    if (x < 0)
        x += 8191;
    x >>= 13;
    value = index * 7;
    tmp = value * 7;
    tmp <<= 2;
    part = obj->y;
    value = *(int *)((char *)gTerrainViewY + tmp);
    y = part - value;
    if (y < 0)
        y += 8191;
    y >>= 13;
    value = index * 7;
    tmp = value * 7;
    tmp <<= 2;
    part = obj->z;
    value = *(int *)((char *)gTerrainViewZ + tmp);
    z = part - value;
    if (z < 0)
        z += 8191;
    z >>= 13;
    if (abs(x) + abs(y) + abs(z) < 0xB000) {
        part = x * x;
        __asm__("nop\n\tnop" : "=r"(part) : "0"(part)); /* FAKE(asm): retain padding after mflo */
        __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
        value = y * y;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        part += value;
        value = z * z;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        x = gsLengthRoot(part + value);
        if (x < 16384) {
            if (x > 4096)
                y = 2;
            else
                {
                    value = x <= 1024;
                    y = value ^ 1;
                }
            if (index)
                models = gOpponentModelPack;
            else
                models = gPlayerModelPack;
            value = y << 2;
            value = *(int *)(value + (int)models + 4);
            mesh = (int *)(value + 12);
            if (obj->mesh != mesh) {
                __asm__ volatile("" : : : "$5", "memory"); /* FAKE(asm): reload object fields */
                obj->mesh = mesh;
                GsLinkObject4(mesh, &obj->model, 0);
            }
            return y;
        }
    }
    y = 3;
    __asm__("" : "=r"(y) : "0"(y)); /* FAKE(asm): preserve load and argument order */
    return y;
}
