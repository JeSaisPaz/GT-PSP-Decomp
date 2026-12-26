/* GT PSP EBOOT 0x000cb7dc - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cb7dc_op(GenObj_t11_arg0_7351f7 *arg)
{
  void *ref;
  float fvalue;
  float fvalue2;
  ref = r2_fn_a_000fa518(GT_LOAD_P(void, arg->f_c_ptr));
  fvalue = (float) r2_fn_000f7028(ref);
  fvalue2 = GenDivF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(arg->f_ac)), fvalue);
  if (fvalue2 < 0.25f)
  {
    arg->f_e0 = 0;
  }
  else
    if (fvalue2 < 0.5f)
  {
    arg->f_e0 = 1;
  }
  else
    if (fvalue2 < 0.75f)
  {
    arg->f_e0 = 2;
  }
  else
    if (fvalue2 < 1.0f)
  {
    arg->f_e0 = 3;
  }
  else
  {
    arg->f_e0 = 4;
  }
  arg->f_dc = GenDivF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(arg->f_ac)), fvalue);
  return;
}
