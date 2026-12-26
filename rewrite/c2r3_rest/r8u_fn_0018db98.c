/* GT PSP EBOOT 0x0018db98 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0020cc54(void * p0);

void r8u_fn_0018db98(R8uV0018db98_0 * value, u32 value2, float fvalue3)
{
  (void) value2;
  (void) fvalue3;
    R8uV0018db98_x * ptr = 0;

    ptr = GT_LOAD_P(void, value->f_9c);
    if (ptr != 0) {
        r8u_vcfn_0018db98_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0018db98_1, ptr->f_0)->f_1b8), ptr);
    }
    r8u_call_0020cc54(value);
    return;
}