/* GT PSP EBOOT 0x00459dd8 - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern u32 r8u_call_00331f60(u32 p0);
extern void r8u_call_0035d0c0(void * p0, u32 p1);
extern u32 r8u_call_0036061c(u32 p0);
extern void * r8u_call_00375a88(u32 p0, u32 p1, u32 p2);
extern u8 r8u_data_004d77f0[];

void r8u_fn_00459dd8(R8uV00459dd8_0 * self, u32 value2, u32 value3, s32 value4)
{
    s32 tmp;
    u32 tmp2;

    self->f_4 = (u32)(value4 != 0);
    GT_STORE_P(self->f_0 , r8u_data_004d77f0);
    self->f_8 = 0;
    tmp = r8u_call_00331f60(value3);
    tmp2 = r8u_call_0036061c(tmp + 1);
    r8u_call_00375a88(tmp2,value3,tmp + 1);
    self->f_10 = tmp2;
    r8u_call_0035d0c0(self,value2);
    return;
}