/* GT PSP EBOOT 0x000e1148 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000e1148_op(GenObj_t10_arg0_396fdd *ctx, void *arg_b, s32 arg_c)
{
  GenObj_t10_000e1148_ptr *item;
  s32 status;
  if (arg_c == 0)
  {
    GT_LOAD_P(GenObj_t10_000e1148_ptr, ctx->f_0)->f_124 = 0;
    item = GT_LOAD_P(void, GT_LOAD_P(GenObj_t10_000e1148_ptr, ctx->f_0)->f_120_ptr1);
    item->f_6 = 0;
    item->f_0 = 0;
    item->f_2 = 0;
    item->f_4 = 0;
  }
  else
  {
    status = r2_fn_000e111c(ctx);
    if (status != 0)
    {
      r2_fn_a_00375a88(GT_LOAD_P(void, GT_LOAD_P(GenObj_t10_000e1148_ptr, ctx->f_0)->f_120_ptr1), arg_b, arg_c << 1);
      GT_LOAD_P(GenObj_t10_000e1148_ptr, ctx->f_0)->f_124 = arg_c;
    }
  }
  return;
}
