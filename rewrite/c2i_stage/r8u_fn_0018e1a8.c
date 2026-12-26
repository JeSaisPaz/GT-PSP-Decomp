/* GT PSP EBOOT 0x0018e1a8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001fbd5c(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004c8310[];
extern u8 r8u_data_004c84f0[];

u32 r8u_fn_0018e1a8(R8uV0018e1a8_0 * self)
{
    GT_STORE_P(self->f_0 , r8u_data_004c8310);
    GT_STORE_P(self->f_38 , r8u_data_004c84f0);
    r8u_call_001fbd5c(self);
    r8u_call_00331254(self,0xa4,4);
    return 0;
}