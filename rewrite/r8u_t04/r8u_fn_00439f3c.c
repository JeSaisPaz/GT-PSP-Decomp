/* GT PSP EBOOT 0x00439f3c - translated from EBOOT decompilation */
#include "r8u_t04.h"

extern void r8u_call_0031a1c0(void * p0);
extern void r8u_call_0031a334(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004cdd88[];

void r8u_fn_00439f3c(R8uV00439f3c_0 * self, u32 value2, u32 value3_word)
{
    u8 value3 = (u8) value3_word;
    r8u_call_0031a334(self,value2,value3);
    GT_STORE_P(self->f_0 , r8u_data_004cdd88);
    self->f_14 = 0;
    r8u_call_0031a1c0(self);
    return;
}