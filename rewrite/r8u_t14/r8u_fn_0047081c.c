/* GT PSP EBOOT 0x0047081c - translated from EBOOT decompilation */
#include "r8u_t14.h"

extern void * r8u_call_004706f0(u32 p0, u32 p1, u32 p2);

void *r8u_fn_0047081c(R8uV0047081c_0 * self, u32 value2)
{
    void * tmp;

    tmp = r8u_call_004706f0(0,0,value2);
    GT_STORE_P(self->f_0 , tmp);
    return tmp;
}