/* GT PSP EBOOT 0x0043857c - translated from EBOOT decompilation */
#include "r8u_t03.h"
#include "../include/gt_fpu.h"

void r8u_fn_0043857c(float value_f, R8uV0043857c_0 * value2)
{
    u32 value = gt_fpu_bits(value_f);
    value2->f_8 = value;
    return;
}