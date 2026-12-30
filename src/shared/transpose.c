typedef short Half;

Half *gsTransposeMatrix(const Half *src, Half *dst) {
    /* FAKE(asm): keep the two rows in flight in the SDK load order */
    register Half *p __asm__("$5") = dst;
    register Half *ret __asm__("$2");
    register int x __asm__("$9");
    register int y __asm__("$10");
    register int z __asm__("$11");

    x = src[0];
    __asm__("" : "=r"(p) : "0"(p), "r"(x)); /* FAKE(asm): keep the output address in a1 */
    ret = p;
    __asm__("" : "=r"(ret) : "0"(ret), "r"(x)); /* FAKE(asm): set the return pointer during the first load delay */
    p[0] = x;
    y = src[3];
    x = src[6];
    p[1] = y;
    z = src[1];
    p[2] = x;
    y = src[4];
    p[3] = z;
    x = src[7];
    p[4] = y;
    z = src[2];
    p[5] = x;
    y = src[5];
    p[6] = z;
    x = src[8];
    p[7] = y;
    p[8] = x;
    return ret;
}
