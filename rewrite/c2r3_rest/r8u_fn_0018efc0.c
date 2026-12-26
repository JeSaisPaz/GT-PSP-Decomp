/* GT PSP EBOOT 0x0018efc0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00209658(void * p0);
extern u8 r8u_data_004c8098[];
extern u8 r8u_data_004c82f0[];

void r8u_fn_0018efc0(R8uV0018efc0_0 * self)
{
    r8u_call_00209658(self);
    GT_STORE_P(self->f_0 , r8u_data_004c8098);
    GT_STORE_P(self->f_38 , r8u_data_004c82f0);
    self->f_138 = 0;
    self->f_120 = 0;
    self->f_124 = 0;
    self->f_128 = 0;
    self->f_12c = 0;
    self->f_130 = 0;
    self->f_134 = 0;
    return;
}