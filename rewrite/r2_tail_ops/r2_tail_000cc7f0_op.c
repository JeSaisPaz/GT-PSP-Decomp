/* GT PSP EBOOT 0x000cc7f0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cc7f0_op(float fvalue, GenObj_t10_arg1_8e0cdf *ctx_b, s32 value3, void *arg_d)
{
  float fvalue2;
  float fvalue4;
  fvalue2 = (float) r2_fn_000f7028(arg_d);
  fvalue4 = fvalue;
  if (fvalue2 < fvalue)
  {
    value3 = value3 + 1;
    fvalue4 = (float) r2_fn_000f7028(arg_d);
    fvalue4 = GenSubF(fvalue, fvalue4);
  }
  if (fvalue < 0.0f)
  {
    value3 = value3 - 1;
    fvalue4 = (float) r2_fn_000f7028(arg_d);
    fvalue4 = GenAddF(fvalue, fvalue4);
  }
  ctx_b->f_10 = value3;
  ctx_b->f_0 = fvalue4;
  ctx_b->f_4 = fvalue4;
  ctx_b->f_1c = value3;
  ctx_b->f_18 = value3;
  ctx_b->f_14 = value3;
  return;
}
