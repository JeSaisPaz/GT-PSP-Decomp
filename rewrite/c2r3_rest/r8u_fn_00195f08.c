/* GT PSP EBOOT 0x00195f08 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00195cb4(u32 p0, u32 p1);
extern void r8u_call_001fc574(u32 p0, void * p1);

void r8u_fn_00195f08(u32 value, R8uV00195f08_x * other)
{
    s32 tmp = 0;

    r8u_call_001fc574(value, other);
    tmp = r8u_vcfn_00195f08_1(GT_LOAD_P(void, GT_LOAD_P(R8uV00195f08_0, other->f_0)->f_16c), other);
    if (tmp == 0) {
        return;
    }
    r8u_call_00195cb4(value,tmp);
    return;
}