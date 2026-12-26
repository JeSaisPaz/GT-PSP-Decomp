/* GT PSP EBOOT 0x001a3644 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_001a2d70(u32 p0, u32 p1);
extern void r8u_call_00257ab8(u32 p0, void * p1);
extern u32 r8u_call_00257c20(u32 p0, u32 p1);

void r8u_fn_001a3644(u32 value, u32 value2)
{
    u32 tmp = 0;
    u32 ptr[4];

    tmp = r8u_call_00257c20(0x3c,4);
    r8u_call_001a2d70(tmp,value2);
    ptr[0] = tmp;
    r8u_call_00257ab8(value,ptr);
    return;
}