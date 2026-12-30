#include "actor.h"

unsigned gLoaderActiveCount, gLoaderVisibleCount;
s16 gLoaderActorAngles, gLoaderActorYaw, gLoaderActorRoll;
extern int gLoaderActorScale[], gLoaderActorOffset[];
extern s16 gLoaderCorners[];
extern int gLoaderActorScreen[];
void buildViewRotation(s16 *, int *);
void gteScaleColumns(int *, int *);
void TransMatrix(int *, int *);
void gsLoadRotation(int *);
void SetTransMatrix(int *);
void RotTrans(s16 *, int *, int *);

void projectLoaderActors(void) {
    int matrix[8];
    int flag[2];
    volatile int stack[14]; /* FAKE(expr): force field reload. */
    register u8 *packet __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register ActorTexture *tex __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register s16 *source __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int *target __asm__("$19"); /* FAKE(asm): preserve register allocation */
    register unsigned j __asm__("$20"); /* FAKE(asm): preserve register allocation */
    register LoaderActor *actor __asm__("$21"); /* FAKE(asm): preserve register allocation */
    register ActorQuad *quad __asm__("$22"); /* FAKE(asm): preserve register allocation */
    register int *screen __asm__("$23"); /* FAKE(asm): preserve register allocation */
    s16 *corners;
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int a __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int b __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int c __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register unsigned d __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register int e __asm__("$8"); /* FAKE(asm): preserve register allocation */

    v = gLoaderActiveCount;
    stack[4] = 0;
    gLoaderVisibleCount = 0;
    if (v) {
        corners = gLoaderCorners + 8;
        screen = gLoaderActorScreen;
        do {
            e = stack[4];
            v = e << 2;
            actor = *(LoaderActor **)((u8 *)gLoaderActive + v);
            v = actor->x;
            u = actor->vx;
            a = actor->scaleRate;
            actor->x = v + u;
            v = actor->y;
            u = actor->vy;
            a >>= 9;
            actor->y = v + u;
            v = (u16)actor->scale;
            u = actor->turnRate;
            v += a;
            u >>= 11;
            actor->scale = v;
            v = (u16)actor->angle;
            a = actor->hidden;
            actor->angle = v + u;
            if (a) continue;
            u = gLoaderVisibleCount;
            v = u + 1;
            gLoaderVisible[u] = actor;
            u = actor->mx;
            c = actor->my;
            __asm__ volatile("" : : : "$4"); /* FAKE(asm): preserve load and argument order */
            a = (int)&gLoaderActorAngles;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            gLoaderVisibleCount = v;
            d = actor->count;
            gLoaderActorAngles = 0;
            gLoaderActorYaw = 0;
            u = -u;
            stack[8] = d;
            v = (u16)actor->angle;
            c = -c;
            stack[6] = 0;
            stack[0] = u;
            stack[2] = c;
            gLoaderActorRoll = v;
            buildViewRotation((s16 *)a, matrix);
            a = (int)matrix;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            u = (int)(gLoaderActorScale + 1);
            __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
            v = actor->scale;
            b = u - 4;
            gLoaderActorScale[0] = v;
            *(int *)u = v;
            gteScaleColumns((int *)a, (int *)b);
            v = ((s16 *)&actor->x)[1];
            e = stack[0];
            d = stack[2];
            gLoaderActorScale[4] = v - e;
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            v = ((s16 *)&actor->y)[1];
            __asm__("" : "=r"(v) : "0"(v) : "$5"); /* FAKE(asm): preserve load and argument order */
            b = (int)gLoaderActorOffset;
            __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
            gLoaderActorScale[5] = v - d;
            TransMatrix(matrix, (int *)b);
            gsLoadRotation(matrix);
            SetTransMatrix(matrix);
            e = stack[8];
            quad = actor->quads;
            if (!e) continue;
            packet = (u8 *)quad + 26;
            do {
                tex = quad->texture;
                d = stack[0];
                u = tex->x;
                a = tex->y;
                u += d;
                v = u;
                corners[-8] = v;
                corners[0] = v;
                e = stack[2];
                j = 0;
                a += e;
                v = a;
                corners[-7] = v;
                corners[-3] = v;
                v = tex->w;
                target = screen;
                v += u;
                corners[4] = v;
                corners[-4] = v;
                v = tex->h;
                source = gLoaderCorners;
                v += a;
                corners[5] = v;
                corners[1] = v;
                do {
                    RotTrans(source, target, flag);
                    target += 4;
                    j++;
                    source += 4;
                } while (j < 4);
                *(u16 *)(packet -14) = *(u16 *)(screen + 0);
                *(u16 *)(packet -12) = *(u16 *)(screen + 1);
                *(u16 *)(packet -6) = *(u16 *)(screen + 4);
                *(u16 *)(packet -4) = *(u16 *)(screen + 5);
                *(u16 *)(packet +2) = *(u16 *)(screen + 8);
                *(u16 *)(packet +4) = *(u16 *)(screen + 9);
                *(u16 *)(packet +10) = *(u16 *)(screen + 12);
                *(u16 *)(packet +12) = *(u16 *)(screen + 13);
                switch (actor->flags) {
                case 1:
                    v = tex->u;
                    packet[14] = v;
                    packet[-2] = v;
                    v = tex->v;
                    packet[-1] = v;
                    packet[-9] = v;
                    v = tex->u;
                    u = tex->w;
                    v += u;
                    packet[6] = v;
                    packet[-10] = v;
                    v = tex->v;
                    u = tex->h;
                    v += u;
                    packet[15] = v;
                    packet[7] = v;
                    break;
                case 2:
                    v = tex->u;
                    packet[6] = v;
                    packet[-10] = v;
                    v = tex->v;
                    packet[15] = v;
                    packet[7] = v;
                    v = tex->u;
                    u = tex->w;
                    v += u;
                    packet[14] = v;
                    packet[-2] = v;
                    v = tex->v;
                    u = tex->h;
                    v += u;
                    packet[-1] = v;
                    packet[-9] = v;
                    break;
                case 3:
                    v = tex->u;
                    packet[14] = v;
                    packet[-2] = v;
                    v = tex->v;
                    packet[15] = v;
                    packet[7] = v;
                    v = tex->u;
                    u = tex->w;
                    v += u;
                    packet[6] = v;
                    packet[-10] = v;
                    v = tex->v;
                    u = tex->h;
                    v += u;
                    packet[-1] = v;
                    packet[-9] = v;
                    break;
                default:
                    v = tex->u;
                    packet[6] = v;
                    packet[-10] = v;
                    v = tex->v;
                    packet[-1] = v;
                    packet[-9] = v;
                    v = tex->u;
                    u = tex->w;
                    v += u;
                    packet[14] = v;
                    packet[-2] = v;
                    v = tex->v;
                    u = tex->h;
                    v += u;
                    packet[15] = v;
                    packet[7] = v;
                    break;
                }
                d = stack[6];
                v = tex->clut;
                d++;
                stack[6] = d;
                *(u16 *)(packet - 8) = v;
                v = tex->page;
                quad++;
                *(u16 *)packet = v;
                e = stack[8];
                packet += 44;
            } while ((v = d < (unsigned)e));
        } while ((d = stack[4], v = gLoaderActiveCount, d++, v = d < (unsigned)v,
                  *(unsigned *)((int)stack + 16) = d, v));
    }
}
