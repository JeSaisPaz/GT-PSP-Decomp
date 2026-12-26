/* GT PSP EBOOT 0x0018fb3c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0018f9d4(u32 p0, u32 p1);
extern void r8u_call_001fc574(u32 p0, void * p1);

void r8u_fn_0018fb3c(u32 value, R8uV0018fb3c_x * other)
{
    s32 tmp = 0;

    r8u_call_001fc574(value, other);
    tmp = r8u_vcfn_0018fb3c_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0018fb3c_0, other->f_0)->f_16c), other);
    if (tmp == 0) {
        return;
    }
    r8u_call_0018f9d4(value,tmp);
    return;
}