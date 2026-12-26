/* GT PSP EBOOT 0x00439f88 - translated from EBOOT decompilation */
#include "r8u_t04.h"

extern void r8u_call_00439f3c(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004d2d20[];

void r8u_fn_00439f88(R8uV00439f88_0 * self, u32 value2, u32 value3)
{
    r8u_call_00439f3c(self,value2,1);
    self->f_18 = value3;
    GT_STORE_P(self->f_0 , r8u_data_004d2d20);
    return;
}