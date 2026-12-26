/* GT PSP EBOOT 0x0018d0cc - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_0018cffc(u32 p0);
extern u32 r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern u32 r8u_call_00257c20(u32 p0, u32 p1);

u32 r8u_fn_0018d0cc(u32 * self)
{
    u32 tmp = 0;
    u32 tmp2 = 0;
    u32 ptr[3];

    tmp = r8u_call_00257c20(0x4d0,4);
    r8u_call_0018cffc(tmp);
    tmp2 = tmp;
    r8u_call_00257ab8(ptr,&tmp2);
    if (self != (void *)ptr) {
        r8u_call_00257ad8(self,ptr[0]);
    }
    return r8u_call_002579ec(ptr);
}