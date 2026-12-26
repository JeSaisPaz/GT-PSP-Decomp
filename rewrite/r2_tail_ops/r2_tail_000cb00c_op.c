/* GT PSP EBOOT 0x000cb00c - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wunused-variable"

u32 r2_tail_000cb00c_op(GenObj_t11_arg0_f8810e *arg)
{
  float *ref;
  s32 index;
  u32 slot;
  s32 status;
  float fvalue;
  status = arg->f_124;
  fvalue = 0.0f;
  if (0 < status)
  {
    index = 0;
    do
    {
      ref = &arg->f_ec;
      index = index + 1;
      arg = (((void *)( arg))) + 4;
      fvalue = GenAddF(fvalue, *ref);
    }
    while (status != index);
  }
  fvalue = GenDivF(GenDivF(fvalue, gt_fpu_cvt_s_w(status)), 0.8f);
  if (fvalue < 0.25f)
    return 0;
  if (fvalue < 0.5f)
    return 1;
  if (fvalue < 0.75f)
    return 2;
  if (fvalue < 1.0f)
    return 3;
  return 4;
}
