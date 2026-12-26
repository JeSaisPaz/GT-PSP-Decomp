/* GT PSP EBOOT 0x00438230 - translated from EBOOT decompilation */
#include "r8u_t03.h"

extern void r8u_call_004381f4(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004d2090[];

void r8u_fn_00438230(R8uV00438230_0 * self, u32 value2, u32 value3)
{
    r8u_call_004381f4(self,value2,1);
    self->f_18 = value3;
    GT_STORE_P(self->f_0 , r8u_data_004d2090);
    return;
}