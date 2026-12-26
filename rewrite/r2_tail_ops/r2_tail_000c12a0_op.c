/* GT PSP EBOOT 0x000c12a0 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wunused-variable"

s32 r2_tail_000c12a0_op(s32 *ctx, s32 arg_b)
{
  GenObj_tailfin_000c12a0_tmp *ref;
  GenObj_tailfin_000c12a0_tmp *outcome;
  outcome = ((GenObj_tailfin_000c12a0_tmp *)( r2_fn_b_000c10c4(ctx, arg_b)));
  if (outcome->f_2 < (-0x7e))
  {
    arg_b = arg_b - 1;
    if (arg_b < 0)
    {
      arg_b = arg_b + (*ctx);
    }
    outcome = ((GenObj_tailfin_000c12a0_tmp *)( r2_fn_b_000c10c4(ctx, arg_b)));
    if (outcome->f_2 != (-0x7f))
    {
      return arg_b;
    }
    arg_b = arg_b - 1;
    if ((-1) < arg_b)
    {
      return arg_b;
    }
    arg_b = arg_b + (*ctx);
  }
  return arg_b;
}
