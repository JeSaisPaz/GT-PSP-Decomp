/* GT PSP EBOOT 0x001d5b88 - true tail call to 0x001d5a84. */
#include "b07_proj_r2_01.h"

void gen_tail_001d5b88(void *value, float value_float)
{
    /* delay slot of j 0x1d5a84: swc1 $f12,0x90(a0) */
    *(float *) (((void *) value) + 0x90) = value_float;
    gen_tailcallee_001d5b88_001d5a84(value);
    return;
}
