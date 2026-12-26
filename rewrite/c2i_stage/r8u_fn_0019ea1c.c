/* GT PSP EBOOT 0x0019ea1c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00209d40(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004b6aa8[];
extern u8 r8u_data_004b6d00[];

u32 r8u_fn_0019ea1c(R8uV0019ea1c_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004b6aa8);
    GT_STORE_P(self->f_38 , r8u_data_004b6d00);
    r8u_call_00209d40(self);
    r8u_call_00331254(self,0x120,4);
    return 0;
}