/* GT PSP EBOOT 0x001964e0 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_001f8750(void * p0);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004c7ba8[];
extern u8 r8u_data_004c7e00[];

void r8u_fn_001964e0(R8uV001964e0_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004c7ba8);
    GT_STORE_P(self->f_38 , r8u_data_004c7e00);
    if (self->f_138 != 0) {
        r8u_call_00257930(self->f_138);
    }
    r8u_call_001f8750(self);
    r8u_call_00331254(self,0x140,4);
}