/* GT PSP EBOOT 0x0044b420 - translated from EBOOT decompilation */
#include "r8u_t10.h"

extern u32 r8u_call_00316c1c(void * p0);

s32 r8u_fn_0044b420(R8uV0044b420_0 * value, R8uV0044b420_1 * value2)
{
    s32 tmp;

    tmp = 0;
    if (value2->f_14 != value2->f_4) {
        tmp = r8u_call_00316c1c((void *)(((u8 *)value2)+ 0x14));
    }
    return tmp == value->f_8;
}