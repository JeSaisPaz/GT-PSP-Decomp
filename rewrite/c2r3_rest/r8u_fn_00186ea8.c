/* GT PSP EBOOT 0x00186ea8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00185414(u32 p0);
extern void r8u_call_001856cc(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_002692d4(void * p0, u32 p1);
extern u8 r8u_data_0049f9f0[];

void r8u_fn_00186ea8(void * self, u8 * other)
{
    u32 tmp = 0;
    u32 tmp2 = 0;
    s32 ptr[3];

    r8u_call_001856cc(ptr, other);
    if (ptr[0] == 0) {
        r8u_call_00257b7c(r8u_data_0049f9f0);
    }
    tmp = r8u_call_00185414(ptr[0]);
    r8u_call_002692d4(&tmp2,tmp);
    if ((void *)self != (void *)&tmp2) {
        r8u_call_00257ad8(self,tmp2);
    }
    r8u_call_002579ec(&tmp2);
    r8u_call_002579ec(ptr);
    return;
}