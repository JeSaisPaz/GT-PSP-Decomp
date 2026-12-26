/* GT PSP EBOOT 0x0047282c - translated from EBOOT decompilation */
#include "r8u_t15.h"

extern void * r8u_call_00472750(u32 p0, u32 p1, u32 p2);

void *r8u_fn_0047282c(R8uV0047282c_0 * self, u32 value2, u32 value3, u32 value4)
{
    void * tmp;

    tmp = r8u_call_00472750(value2,value3,value4);
    GT_STORE_P(self->f_0 , tmp);
    return tmp;
}