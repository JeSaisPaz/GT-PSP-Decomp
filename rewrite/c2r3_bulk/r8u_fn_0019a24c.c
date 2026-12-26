/* GT PSP EBOOT 0x0019a24c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_0019e9e4(void * p0);
extern void r8u_call_002579ec(void * p0);
extern u8 r8u_data_004c75f8[];
extern u8 r8u_data_004c7850[];

u32 r8u_fn_0019a24c(R8uV0019a24c_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004c75f8);
    GT_STORE_P(self->f_38 , r8u_data_004c7850);
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x5b));
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x5a));
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x59));
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x58));
    return r8u_call_0019e9e4(self);
}