/* GT PSP EBOOT 0x00459c90 - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern void * r8u_call_00358274(void);
extern void r8u_call_0035d0c0(void * p0, u32 p1);
extern u8 r8u_data_004d77f0[];

void r8u_fn_00459c90(R8uV00459c90_0 * self, u32 value2, s32 value3)
{
    void * tmp;

    self->f_4 = (u32)(value3 != 0);
    GT_STORE_P(self->f_0 , r8u_data_004d77f0);
    self->f_8 = value2;
    tmp = r8u_call_00358274();
    GT_STORE_P(self->f_10 , tmp);
    r8u_call_0035d0c0(self,0);
    return;
}