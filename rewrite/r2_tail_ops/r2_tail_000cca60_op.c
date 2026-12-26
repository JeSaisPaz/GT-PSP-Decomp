/* GT PSP EBOOT 0x000cca60 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cca60_op(GenObj_t06_arg0_f1f5fd *ctx, u32 arg_b)
{
  float fvalue;
  fvalue = (float) r2_fn_a_000f7100(gt_fpu_from_bits(gt_u32_from_ptr(GT_LOAD_P(void, ctx->f_0))), ctx->f_4, arg_b, 0);
  if (0.0f <= fvalue)
  {
    ctx->f_3c = 0;
  }
  else
  {
    ctx->f_3c = 1;
  }
  return;
}
