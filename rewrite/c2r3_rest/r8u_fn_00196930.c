/* GT PSP EBOOT 0x00196930 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001906bc(void * p0);
extern u8 r8u_data_004c5138[];
extern u8 r8u_data_004c5390[];

void r8u_fn_00196930(R8uV00196930_0 * self)
{
    r8u_call_001906bc(self);
    GT_STORE_P(self->f_0 , r8u_data_004c5138);
    GT_STORE_P(self->f_38 , r8u_data_004c5390);
    self->f_12a = 0;
    self->f_120 = 0;
    self->f_122 = 0;
    self->f_124 = 0;
    self->f_126 = 0;
    self->f_128 = 0;
    return;
}