/* GT PSP EBOOT 0x001ab890 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_003f78dc(void * p0, u32 p1);

void r8u_fn_001ab890(R8uV001ab890_0 * value)
{
    R8uV001ab890_x * ptr = 0;

    value->f_70 = 5;
    value->f_108 = 0;
    value->f_10c = 0;
    value->f_120 = 1;
    r8u_call_003f78dc((void *)(((u8 *)value)+ 0x18),10);
    r8u_call_003f78dc((void *)(((u8 *)value)+ 0x24),10);
    r8u_call_003f78dc((void *)(((u8 *)value)+ 0x30),10);
    ptr = GT_LOAD_P(void, value->f_bc);
    if (ptr == 0) {
        return;
    }
    r8u_vcfn_001ab890_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001ab890_1, ptr->f_0)->f_160), ptr, value);
    return;
}