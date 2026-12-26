/* GT PSP EBOOT 0x004384e0 - translated from EBOOT decompilation */
#include "r8u_t03.h"

extern void r8u_call_00320954(void * p0, u32 p1, u32 p2, u32 p3);
extern u8 r8u_data_004d2350[];

void r8u_fn_004384e0(R8uV004384e0_0 * self, u32 value2, u32 value3)
{
    r8u_call_00320954(self,value2,8,value3);
    GT_STORE_P(self->f_0 , r8u_data_004d2350);
    return;
}