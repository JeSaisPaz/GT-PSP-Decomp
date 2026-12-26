/* GT PSP EBOOT 0x00429e90 - translated from EBOOT decompilation */
#include "r8u_t01.h"

extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00360654(void * p0);
extern u8 r8u_data_004ba7c8[];
extern u8 r8u_data_004d08a8[];

void r8u_fn_00429e90(R8uV00429e90_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004d08a8);
    r8u_call_002579ec((void *)(((u32 *)self)+ 1));
    GT_STORE_P(self->f_0 , r8u_data_004ba7c8);
    r8u_call_00360654(self);
    return;
}