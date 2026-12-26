/* GT PSP EBOOT 0x00196490 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_001f8750(void * p0);
extern void r8u_call_00257930(u32 p0);
extern u8 r8u_data_004c7ba8[];
extern u8 r8u_data_004c7e00[];

u32 r8u_fn_00196490(R8uV00196490_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004c7ba8);
    GT_STORE_P(self->f_38 , r8u_data_004c7e00);
    if (self->f_138 != 0) {
        r8u_call_00257930(self->f_138);
    }
    return r8u_call_001f8750(self);
}