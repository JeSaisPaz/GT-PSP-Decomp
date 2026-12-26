/* GT PSP EBOOT 0x004381f4 - translated from EBOOT decompilation */
#include "r8u_t03.h"

extern void r8u_call_0031a1c0(void * p0);
extern void r8u_call_0031a334(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004cddb8[];

void r8u_fn_004381f4(R8uV004381f4_0 * self, u32 value2, u32 value3_word)
{
    u8 value3 = (u8) value3_word;
    r8u_call_0031a334(self,value2,value3);
    GT_STORE_P(self->f_0 , r8u_data_004cddb8);
    self->f_14 = 0;
    r8u_call_0031a1c0(self);
    return;
}