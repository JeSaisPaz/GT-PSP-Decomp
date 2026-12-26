/* GT PSP EBOOT 0x0018e18c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001fbd5c(void * p0);
extern u8 r8u_data_004c8310[];
extern u8 r8u_data_004c84f0[];

void r8u_fn_0018e18c(R8uV0018e18c_0 * self)
{
    GT_STORE_P(self->f_38 , r8u_data_004c84f0);
    GT_STORE_P(self->f_0 , r8u_data_004c8310);
    r8u_call_001fbd5c(self);
    return;
}