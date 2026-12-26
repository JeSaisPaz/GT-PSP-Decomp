/* GT PSP EBOOT 0x0019174c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00190d78(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004c5ae8[];
extern u8 r8u_data_004c5d40[];

u32 r8u_fn_0019174c(R8uV0019174c_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004c5ae8);
    GT_STORE_P(self->f_38 , r8u_data_004c5d40);
    r8u_call_00190d78(self);
    r8u_call_00331254(self,0x130,4);
    return 0;
}