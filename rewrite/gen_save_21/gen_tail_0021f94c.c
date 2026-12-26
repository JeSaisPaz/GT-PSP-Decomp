/* GT PSP EBOOT 0x0021f94c - true tail call to 0x0021f8a8. */
#include "gen_save_21.h"

u32 gen_tail_0021f94c(float value_float, u32 value2)
{
    /* delay slot of j 0x21f8a8: swc1 $f12,0x80(a0); a0 passes through */
    *(float *) gt_ptr_from_u32(value2 + 0x80) = value_float;
    return gen_tailcallee_0021f94c_0021f8a8(value2);
}
