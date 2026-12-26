/* GT PSP EBOOT 0x000cbc48 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000cbc48_op(GenObj_t08_arg0_f459df *ctx)
{
  GenObj_t08_000cbc48_fval *item;
  s32 status;
  u32 outcome;
  item = r2_fn_a_000d6788(ctx->f_0, ctx->f_10);
  outcome = 0;
  if ((item->f_14 == item->f_18) && (item->f_c <= item->f_0))
  {
    outcome = r2_fn_000fa518(GT_LOAD_P(s32, ctx->f_c));
    status = r2_fn_b_000f7144(gt_fpu_from_bits(gt_u32_from_ptr(GT_LOAD_P(void, ctx->f_138))), item->f_4, item->f_0, outcome);
    outcome = 1;
    if (status < 1)
    {
      outcome = 0;
    }
  }
  return outcome;
}
