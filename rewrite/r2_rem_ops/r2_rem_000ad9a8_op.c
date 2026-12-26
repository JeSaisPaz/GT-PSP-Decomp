/* GT PSP EBOOT 0x000ad9a8 - true tail call to 0x000ad7a8. */
#include "r2_rem_ops.h"

u32 r2_rem_000ad9a8_op(GenTailObj_000ad9a8 *value, u32 value2, u32 value3, float fvalue4)
{
  (void) fvalue4;
    (void)value;
    (void)value2;
    (void)value3;
    return r2_tailcallee_000ad9a8_000ad7a8(fvalue4, gt_ptr_from_u32((u32)(value->f_4)), value2, value3);
}
