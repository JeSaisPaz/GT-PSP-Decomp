/* GT PSP EBOOT 0x0046bde4 - translated from EBOOT decompilation */
#include "r8u_t14.h"

extern void r8u_call_0035a0ec(void * p0);
extern u8 r8u_data_004d7d28[];
extern u8 r8u_data_004d7df0[];

void r8u_fn_0046bde4(R8uV0046bde4_0 * self, u32 value2)
{
    GT_STORE_P(self->f_0 , r8u_data_004d7df0);
    self->f_4 = 0;
    self->f_8 = 0;
    self->f_c = 0;
    self->f_10 = 0;
    self->f_14 = 0;
    self->f_18 = 0;
    r8u_call_0035a0ec((void *)(((u32 *)self)+ 7));
    self->f_24 = 0xffffffff;
    GT_STORE_P(self->f_0 , r8u_data_004d7d28);
    self->f_20 = value2;
    return;
}