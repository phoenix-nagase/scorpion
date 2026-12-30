#include "../shared/gte_packet.h"

U *gsColorFT3(U *data, U verts, U *buf, int len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$6","$7");
    START_BATCH(INDEX(5));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        in += 7; KEEP(in);
        INDEX(5);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip"); GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz3");
        GTE_READ(7,bucket);
        GTE_OP("nop");
        LINK_PACKET(7);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
advance:
        out += 16; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}

U *gsUnlitFT3(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(UNLIT(4));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        in += 6; KEEP(in);
        UNLIT(4);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip"); GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz3");
        GTE_READ(7,bucket);
        GTE_OP("nop");
        LINK_PACKET(7);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
advance:
        out += 16; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}

U *gsLitFT3(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(LIT(4));
    do {
        LOAD_LIT_VERTICES();
        bucket = ((signed char *)in)[3]; KEEP(bucket);
        a = 0x808080; KEEP(a);
        bucket <<= 24; KEEP(bucket);
        a |= bucket; GTE_WRITE(6,a);
        LOW_VERTEX(old,x,normals);
        in += 6; KEEP(in);
        LIT(4);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip"); GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz3");
        GTE_VERTEX(old);
        GTE_READ(7,bucket);
        GTE_OP("nop");
        GTE_OP("nccs");
        LINK_PACKET(7);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_STORE(22,out,4);
advance:
        out += 16; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}

U *gsFogFT3(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(LIT(4));
    do {
        LOAD_LIT_VERTICES();
        bucket = ((signed char *)in)[3]; KEEP(bucket);
        a = 0x808080; KEEP(a);
        bucket <<= 24; KEEP(bucket);
        a |= bucket; GTE_WRITE(6,a);
        LOW_VERTEX(old,x,normals);
        in += 6; KEEP(in);
        LIT(4);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip"); GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz3");
        GTE_VERTEX(old);
        GTE_READ(7,bucket);
        GTE_OP("nop");
        GTE_OP("ncds");
        LINK_PACKET(7);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_STORE(22,out,4);
advance:
        out += 16; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}
