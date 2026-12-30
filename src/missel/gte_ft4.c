#include "../shared/gte_packet.h"

U *gsColorFT4(U *data, U verts, U *buf, int len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$6","$7");
    START_BATCH(INDEX(6));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        b = ((unsigned short *)in)[15];
        in += 8; KEEP(in);
        b <<= 3; KEEP(b); b += verts; KEEP(b);
        INDEX(6);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip");
        GTE_VERTEX(b);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_RUN("rtps");
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz4");
        GTE_READ(7,bucket);
        GTE_STORE(14,out,32);
        LINK_PACKET(9);
advance:
        out += 20; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}

U *gsUnlitFT4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(UNLIT(5));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        b = ((unsigned short *)in)[14];
        in += 8; KEEP(in);
        b <<= 3; KEEP(b); b += verts; KEEP(b);
        UNLIT(5);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip");
        GTE_VERTEX(b);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_RUN("rtps");
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz4");
        GTE_READ(7,bucket);
        GTE_STORE(14,out,32);
        LINK_PACKET(9);
advance:
        out += 20; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}

U *gsLitFT4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(LIT(5));
    do {
        LOAD_LIT();
        b = ((unsigned short *)in)[14];
        in += 8; KEEP(in);
        b <<= 3; KEEP(b); b += verts; KEEP(b);
        LIT(5);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip");
        GTE_VERTEX(b);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_RUN("rtps");
        bucket = ((signed char *)in)[-29]; KEEP(bucket);
        a = 0x808080; KEEP(a);
        bucket <<= 24; KEEP(bucket);
        a |= bucket; GTE_WRITE(6,a);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz4");
        GTE_VERTEX(old);
        GTE_READ(7,bucket);
        GTE_OP("nop");
        GTE_OP("nccs");
        LINK_PACKET(9);
        GTE_STORE(14,out,32);
        GTE_STORE(22,out,4);
advance:
        out += 20; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}

U *gsFogFT4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(LIT(5));
    do {
        LOAD_LIT();
        b = ((unsigned short *)in)[14];
        in += 8; KEEP(in);
        b <<= 3; KEEP(b); b += verts; KEEP(b);
        LIT(5);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip");
        GTE_VERTEX(b);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_RUN("rtps");
        bucket = ((signed char *)in)[-29]; KEEP(bucket);
        a = 0x808080; KEEP(a);
        bucket <<= 24; KEEP(bucket);
        a |= bucket; GTE_WRITE(6,a);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz4");
        GTE_VERTEX(old);
        GTE_READ(7,bucket);
        GTE_OP("nop");
        GTE_OP("ncds");
        LINK_PACKET(9);
        GTE_STORE(14,out,32);
        GTE_STORE(22,out,4);
advance:
        out += 20; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}
