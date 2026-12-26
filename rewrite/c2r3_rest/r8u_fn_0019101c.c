/* GT PSP EBOOT 0x0019101c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001906bc(void * p0);
extern u8 r8u_data_004c5ae8[];
extern u8 r8u_data_004c5d40[];

void r8u_fn_0019101c(R8uV0019101c_0 * self)
{
    r8u_call_001906bc(self);
    GT_STORE_P(self->f_0 , r8u_data_004c5ae8);
    GT_STORE_P(self->f_38 , r8u_data_004c5d40);
    self->f_128 = 0;
    self->f_120 = 0;
    self->f_124 = 0;
    return;
}