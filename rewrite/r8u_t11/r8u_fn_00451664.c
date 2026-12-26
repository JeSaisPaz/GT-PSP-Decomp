/* GT PSP EBOOT 0x00451664 - translated from EBOOT decompilation */
#include "r8u_t11.h"

extern void r8u_call_00361660(void * p0);
extern u8 r8u_data_004d7174[];
extern u8 r8u_data_004d7188[];

void r8u_fn_00451664(R8uV00451664_0 * self)
{
    r8u_call_00361660((void *)(((u32 *)self)+ 2));
    GT_STORE_P(self->f_8 , r8u_data_004d7188);
    self->f_7c = 0;
    self->f_8c = 0;
    GT_STORE_P(self->f_0 , r8u_data_004d7174);
    self->f_4 = 0;
    self->f_78 = 0;
    self->f_7d = 0;
    self->f_80 = 0;
    self->f_84 = 0;
    self->f_88 = 0;
    return;
}