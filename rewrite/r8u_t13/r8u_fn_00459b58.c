/* GT PSP EBOOT 0x00459b58 - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern void * r8u_call_00358274(void);
extern void r8u_call_0035d0c0(void * p0, u32 p1);
extern u8 r8u_data_004d77f0[];

void r8u_fn_00459b58(R8uV00459b58_0 * self, s32 value2)
{
    void * tmp;

    self->f_4 = (u32)(value2 != 0);
    GT_STORE_P(self->f_0 , r8u_data_004d77f0);
    self->f_8 = 0;
    tmp = r8u_call_00358274();
    GT_STORE_P(self->f_10 , tmp);
    r8u_call_0035d0c0(self,0);
    return;
}