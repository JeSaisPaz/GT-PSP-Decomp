/* GT PSP EBOOT 0x0029de6c - true tail call to 0x0029dbe4. */
#include "r5_up86.h"

u32 r5_tail_0029de6c(float fvalue, void *value)
{
    return r5_tailcallee_0029de6c_0029dbe4(value, gt_fpu_bits(fvalue));
}
