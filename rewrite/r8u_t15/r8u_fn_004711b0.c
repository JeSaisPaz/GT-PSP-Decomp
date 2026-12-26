/* GT PSP EBOOT 0x004711b0 - translated from EBOOT decompilation */
#include "r8u_t15.h"

extern void * r8u_call_00470fac(void * p0, u32 p1, u32 p2, u32 p3, u32 p4);

void *r8u_fn_004711b0(R8uV004711b0_0 * self, s32 value2, u32 value3, s8 value4)
{
    return r8u_call_00470fac(self,value2 - self->f_0,0,value3,(s32)value4);
}