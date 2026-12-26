/* GT PSP EBOOT 0x00470a04 - translated from EBOOT decompilation */
#include "r8u_t15.h"

extern u32 r8u_call_00331f60(u32 p0, u32 p1);
extern void * r8u_call_0047088c(u32 p0, u32 p1, u32 p2, u32 p3);

void *r8u_fn_00470a04(R8uV00470a04_0 * self, s32 value2, u32 value3)
{
    void * tmp;
    s32 tmp2;

    tmp2 = -1;
    if (value2 != 0) {
        tmp2 = r8u_call_00331f60(value2,0xffffffff);
        tmp2 = value2 + tmp2;
    }
    tmp = r8u_call_0047088c(value2,tmp2,value3,value2);
    GT_STORE_P(self->f_0 , tmp);
    return tmp;
}