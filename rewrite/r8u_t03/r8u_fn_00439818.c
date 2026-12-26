/* GT PSP EBOOT 0x00439818 - translated from EBOOT decompilation */
#include "r8u_t03.h"

extern void r8u_call_002bc194(void * p0);
extern void r8u_call_003306b4(void * p0);
extern void r8u_call_00360654(void * p0);
extern u8 r8u_data_004d2a18[];

void r8u_fn_00439818(R8uV00439818_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004d2a18);
    r8u_call_003306b4((void *)(((u32 *)self)+ 0x2a));
    r8u_call_002bc194(self);
    r8u_call_00360654(self);
    return;
}