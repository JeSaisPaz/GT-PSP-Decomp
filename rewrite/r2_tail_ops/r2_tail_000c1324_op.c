/* GT PSP EBOOT 0x000c1324 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000c1324_op(GenObj_tailfin_arg0_682b06 *ctx, s32 arg_b)
{
  GenObj_tailfin_000c1324_tmp *outcome;
  GenObj_tailfin_000c1324_tmp *item;
  s32 count;
  outcome = ((GenObj_tailfin_000c1324_tmp *)( r2_fn_b_000c10c4(ctx, arg_b)));
  if (outcome->f_2 < (-0x7e))
  {
    if (outcome->f_2 == (-0x7f))
    {
      count = ctx->f_0;
      arg_b = arg_b + 1;
      if (count <= arg_b)
      {
        arg_b = arg_b - count;
      }
      item = ((GenObj_tailfin_000c1324_tmp *)( r2_fn_b_000c10c4(ctx, arg_b)));
      if ((-0x7f) < item->f_2)
      {
        return arg_b;
      }
      arg_b = arg_b + 1;
      if (arg_b < count)
      {
        return arg_b;
      }
      arg_b = arg_b - count;
    }
    else
    {
      arg_b = arg_b + 1;
      if (ctx->f_0 <= arg_b)
      {
        arg_b = arg_b - ctx->f_0;
      }
    }
  }
  return arg_b;
}
