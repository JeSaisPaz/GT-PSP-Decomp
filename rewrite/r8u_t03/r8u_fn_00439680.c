/* GT PSP EBOOT 0x00439680 - translated from EBOOT decompilation */
#include "r8u_t03.h"

extern void r8u_call_002bc194(void * p0);
extern void r8u_call_003306b4(void * p0);
extern void r8u_call_00360654(void * p0);
extern u8 r8u_data_004d2970[];

void r8u_fn_00439680(R8uV00439680_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004d2970);
    r8u_call_003306b4((void *)(((u32 *)self)+ 0x18));
    r8u_call_002bc194(self);
    r8u_call_00360654(self);
    return;
}