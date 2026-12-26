/* GT PSP EBOOT 0x0018ff1c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_00209d40(void * p0);
extern void r8u_call_00257930(u32 p0);
extern u8 r8u_data_004c49d0[];
extern u8 r8u_data_004c4c28[];

u32 r8u_fn_0018ff1c(R8uV0018ff1c_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004c49d0);
    GT_STORE_P(self->f_38 , r8u_data_004c4c28);
    if (self->f_144 != 0) {
        r8u_call_00257930(self->f_144);
    }
    return r8u_call_00209d40(self);
}