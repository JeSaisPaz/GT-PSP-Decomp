/* GT PSP EBOOT 0x00198a9c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_001b6380(void * p0);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_002579ec(void * p0);
extern u8 r8u_data_004b8ab0[];

u32 r8u_fn_00198a9c(R8uV00198a9c_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004b8ab0);
    r8u_call_002579ec((void *)(((u32 *)self)+ 10));
    r8u_call_002579ec((void *)(((u32 *)self)+ 9));
    if (self->f_20 != 0) {
        r8u_call_00257930(self->f_20);
    }
    return r8u_call_001b6380(self);
}