/* GT PSP EBOOT 0x0018db10 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001fb16c(void * p0);
extern u8 r8u_data_004c8310[];
extern u8 r8u_data_004c84f0[];

void r8u_fn_0018db10(R8uV0018db10_0 * self)
{
    r8u_call_001fb16c(self);
    GT_STORE_P(self->f_0 , r8u_data_004c8310);
    GT_STORE_P(self->f_38 , r8u_data_004c84f0);
    self->f_a0 = 0;
    self->f_9c = 0;
    return;
}