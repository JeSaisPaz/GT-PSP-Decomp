/* GT PSP EBOOT 0x0045697c - translated from EBOOT decompilation */
#include "r8u_t12.h"

extern u32 r8u_call_0035dbd0(void * p0);
extern u8 r8u_data_004d77c0[];

u32 r8u_fn_0045697c(R8uV0045697c_0 * self, u32 value2, s32 value3)
{
    u32 tmp;
    u32 ptr[4];

    self->f_4 = (u32)(value3 != 0);
    GT_STORE_P(self->f_0 , r8u_data_004d77c0);
    ptr[0] = value2;
    tmp = r8u_call_0035dbd0(ptr);
    self->f_8 = tmp;
    return tmp;
}