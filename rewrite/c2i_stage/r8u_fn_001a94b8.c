/* GT PSP EBOOT 0x001a94b8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a4b20(u32 p0);
extern float r8u_call_001a4b68(u32 p0);
extern float r8u_call_001a4b80(u32 p0);
extern void r8u_call_001a92f8(u32 p0, void * p1);
extern void r8u_call_00346d64(void * p0, u32 p1, void * p2);

void r8u_fn_001a94b8(u32 value)
{
    float pts[8];  /* sp+0x10: corners (0,0) (w,0) (w,h) (0,h), transformed in place */
    float rect[4]; /* sp+0: min x, min y, width, height */
    float w = r8u_call_001a4b68(value);
    float h = r8u_call_001a4b80(value);
    float maxx;
    float maxy;
    u32 xf;
    s32 i;

    pts[0] = 0.0f; pts[1] = 0.0f;
    pts[2] = w;    pts[3] = 0.0f;
    pts[4] = w;    pts[5] = h;
    pts[6] = 0.0f; pts[7] = h;
    xf = r8u_call_001a4b20(value);
    r8u_call_00346d64(pts, xf, pts);
    rect[0] = maxx = pts[0];
    rect[1] = maxy = pts[1];
    for (i = 1; i != 4; i++) {
        float *pt = pts + (i * 2);
        r8u_call_00346d64(pt, xf, pt);
        if (pt[0] < rect[0]) rect[0] = pt[0];
        if (maxx < pt[0]) maxx = pt[0];
        if (pt[1] < rect[1]) rect[1] = pt[1];
        if (maxy < pt[1]) maxy = pt[1];
    }
    rect[2] = maxx - rect[0];
    rect[3] = maxy - rect[1];
    r8u_call_001a92f8(value, rect);
    return;
}
