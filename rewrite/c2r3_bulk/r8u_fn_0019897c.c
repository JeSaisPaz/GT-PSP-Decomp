/* GT PSP EBOOT 0x0019897c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_00198900(u32 p0, u32 p1, u32 p2, u32 p3, u32 p4);
extern void r8u_call_00257ab8(u32 p0, void * p1);
extern u32 r8u_call_00257c20(u32 p0, u32 p1);

void r8u_fn_0019897c(u32 value, u32 value2, u32 value3, u32 value4, u32 value5)
{
    u32 tmp = 0;
    u32 ptr[4];

    tmp = r8u_call_00257c20(0x2c,4);
    r8u_call_00198900(tmp,value2,value3,value4,value5);
    ptr[0] = tmp;
    r8u_call_00257ab8(value,ptr);
    return;
}