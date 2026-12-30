#include "../shared/gte_packet.h"

U *gsColorF4(U *data, U verts, U *buf, int len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$6","$7");
    START_BATCH(INDEX(2));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        b = ((unsigned short *)in)[7];
        in += 4; KEEP(in);
        b <<= 3; KEEP(b); b += verts; KEEP(b);
        INDEX(2);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip");
        GTE_VERTEX(b);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,12);
        GTE_STORE(14,out,16);
        GTE_RUN("rtps");
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz4");
        GTE_READ(7,bucket);
        GTE_STORE(14,out,20);
        LINK_PACKET(5);
advance:
        out += 12; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}

U *gsUnlitF4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(UNLIT(2));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        b = ((unsigned short *)in)[8];
        in += 5; KEEP(in);
        b <<= 3; KEEP(b); b += verts; KEEP(b);
        UNLIT(2);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip");
        GTE_VERTEX(b);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,12);
        GTE_STORE(14,out,16);
        GTE_RUN("rtps");
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz4");
        GTE_READ(7,bucket);
        GTE_STORE(14,out,20);
        LINK_PACKET(5);
advance:
        out += 12; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}

U *gsLitF4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(LIT(2));
    do {
        LOAD_LIT();
        b = ((unsigned short *)in)[8];
        GTE_LOAD(6,in,4);
        in += 5; KEEP(in);
        b <<= 3; KEEP(b); b += verts; KEEP(b);
        LIT(2);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip");
        GTE_VERTEX(b);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,12);
        GTE_STORE(14,out,16);
        GTE_RUN("rtps");
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz4");
        GTE_VERTEX(old);
        GTE_READ(7,bucket);
        GTE_OP("nop");
        GTE_OP("nccs");
        LINK_PACKET(5);
        GTE_STORE(14,out,20);
        GTE_STORE(22,out,4);
advance:
        out += 12; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}

U *gsFogF4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(LIT(2));
    do {
        LOAD_LIT();
        b = ((unsigned short *)in)[8];
        GTE_LOAD(6,in,4);
        in += 5; KEEP(in);
        b <<= 3; KEEP(b); b += verts; KEEP(b);
        LIT(2);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip");
        GTE_VERTEX(b);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,12);
        GTE_STORE(14,out,16);
        GTE_RUN("rtps");
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz4");
        GTE_VERTEX(old);
        GTE_READ(7,bucket);
        GTE_OP("nop");
        GTE_OP("ncds");
        LINK_PACKET(5);
        GTE_STORE(14,out,20);
        GTE_STORE(22,out,4);
advance:
        out += 12; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}
