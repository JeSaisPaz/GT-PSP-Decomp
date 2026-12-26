/* GT PSP EBOOT 0x00451c74 - translated from EBOOT decompilation */
#include "r8u_t11.h"

extern void r8u_call_00361660(void * p0);
extern void r8u_call_00450a7c(void * p0, u32 p1);
extern u8 r8u_data_004d7174[];
extern u8 r8u_data_004d7188[];

void r8u_fn_00451c74(R8uV00451c74_0 * self, u32 value2)
{
    r8u_call_00361660((void *)(((u32 *)self)+ 2));
    GT_STORE_P(self->f_8 , r8u_data_004d7188);
    self->f_7c = 0;
    GT_STORE_P(self->f_0 , r8u_data_004d7174);
    self->f_4 = 0;
    self->f_78 = 0;
    self->f_7d = 0;
    self->f_80 = 0;
    self->f_84 = 0;
    self->f_88 = 0;
    self->f_8c = 0;
    r8u_call_00450a7c((void *)(((u32 *)self)+ 2),value2);
    return;
}