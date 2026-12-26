/* GT PSP EBOOT 0x000e34d8 - adapted operation */
#include "r2_tail_ops.h"
#include "../include/gt_fpu.h"

float r2_tail_000e34d8_op(GenObj_t06_arg0_c0045c *arg)
{
  u32 *ref;
  float fvalue;
  fvalue = GenBitsF32(((u32)( 0)));
  if (arg->f_8 != 0)
  {
    ref = r2_fn_c_000db13c(arg->f_8, arg->f_4);
    fvalue = gt_fpu_from_bits(*ref);
  }
  return fvalue;
}
