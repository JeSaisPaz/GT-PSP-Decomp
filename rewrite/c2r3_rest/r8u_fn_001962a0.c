/* GT PSP EBOOT 0x001962a0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001649c8(void * p0, u32 p1, u32);
extern void r8u_call_001f7918(void * p0);
extern u8 r8u_data_004c7ba8[];
extern u8 r8u_data_004c7e00[];

void r8u_fn_001962a0(R8uV001962a0_0 * self)
{
    r8u_call_001f7918(self);
    GT_STORE_P(self->f_0 , r8u_data_004c7ba8);
    GT_STORE_P(self->f_38 , r8u_data_004c7e00);
    self->f_120 = 0;
    self->f_124 = 0;
    self->f_128 = 0;
    self->f_12c = 0;
    self->f_130 = 0;
    self->f_134 = 0;
    self->f_138 = 0;
    r8u_call_001649c8(self,0, 0);
    return;
}