/* GT PSP EBOOT 0x0046c8e8 - translated from EBOOT decompilation */
#include "r8u_t14.h"

extern void r8u_call_00361660(void * p0);
extern void r8u_call_00450a7c(void * p0, u32 p1);
extern u8 r8u_data_004d7d94[];
extern u8 r8u_data_004d7da8[];

void r8u_fn_0046c8e8(R8uV0046c8e8_0 * self, u32 value2)
{
    r8u_call_00361660((void *)(((u32 *)self)+ 1));
    GT_STORE_P(self->f_4 , r8u_data_004d7da8);
    self->f_78 = 0;
    GT_STORE_P(self->f_0 , r8u_data_004d7d94);
    self->f_74 = 0;
    self->f_79 = 0;
    self->f_7c = 0;
    self->f_80 = 0;
    self->f_84 = 0;
    self->f_88 = 0;
    r8u_call_00450a7c((void *)(((u32 *)self)+ 1),value2);
    return;
}