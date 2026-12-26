/* GT PSP EBOOT 0x0044b1b4 - translated from EBOOT decompilation */
#include "r8u_t10.h"

extern void r8u_call_00331254(u32 p0);
extern void r8u_call_00360654(void * p0);
extern void r8u_call_0044b124(u32 p0, u32 p1, void * p2);
extern u8 r8u_data_004d53d8[];
extern u8 r8u_data_004d5428[];

void r8u_fn_0044b1b4(R8uV0044b1b4_0 * self)
{
    u8 ptr[16];

    GT_STORE_P(self->f_0 , r8u_data_004d53d8);
    r8u_call_0044b124(self->f_8,self->f_c,ptr);
    if (self->f_8 != 0) {
        r8u_call_00331254(self->f_8);
    }
    GT_STORE_P(self->f_0 , r8u_data_004d5428);
    r8u_call_00360654(self);
    return;
}