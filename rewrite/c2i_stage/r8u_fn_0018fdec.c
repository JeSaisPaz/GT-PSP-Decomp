/* GT PSP EBOOT 0x0018fdec - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00209658(void * p0);
extern void r8u_call_00213b10(void * p0, u32 p1);
extern u8 r8u_data_004c49d0[];
extern u8 r8u_data_004c4c28[];

void r8u_fn_0018fdec(R8uV0018fdec_0 * self, u32 value2)
{
    r8u_call_00209658(self);
    GT_STORE_P(self->f_0 , r8u_data_004c49d0);
    GT_STORE_P(self->f_38 , r8u_data_004c4c28);
    r8u_call_00213b10((void *)(((u32 *)self)+ 0x48),value2);
    self->f_14c = 0;
    self->f_134 = 0;
    self->f_138 = 0;
    self->f_13c = 0;
    self->f_140 = 0;
    self->f_144 = 0;
    self->f_148 = 0;
    return;
}