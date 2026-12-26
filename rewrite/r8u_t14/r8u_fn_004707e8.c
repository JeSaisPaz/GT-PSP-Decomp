/* GT PSP EBOOT 0x004707e8 - translated from EBOOT decompilation */
#include "r8u_t14.h"

extern void * r8u_call_004706f0(u32 p0, u32 p1, u32 p2);

void *r8u_fn_004707e8(R8uV004707e8_0 * self, u32 value2, s32 value3_word, u32 value4)
{
  s8 value3 = (s8) value3_word;
    void * tmp;

    tmp = r8u_call_004706f0(value2,(s32)value3,value4);
    GT_STORE_P(self->f_0 , tmp);
    return tmp;
}