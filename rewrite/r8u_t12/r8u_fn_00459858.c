/* GT PSP EBOOT 0x00459858 - translated from EBOOT decompilation */
#include "r8u_t12.h"

extern void r8u_call_0035cdb8(void * p0, u32 p1);
extern u8 r8u_data_004d7798[];

void r8u_fn_00459858(R8uV00459858_0 * self, s32 value2)
{
    self->f_4 = (u32)(value2 != 0);
    GT_STORE_P(self->f_0 , r8u_data_004d7798);
    self->f_8 = 0;
    r8u_call_0035cdb8(self,0);
    return;
}