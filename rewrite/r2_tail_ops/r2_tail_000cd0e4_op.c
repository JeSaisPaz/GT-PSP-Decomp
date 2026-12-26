/* GT PSP EBOOT 0x000cd0e4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cd0e4_op(GenObj_t16_arg0_c0fa4d *arg, u8 *ctx_b, s32 arg_c, u32 arg_d, s32 arg_e)
{
  u8 status;
  u32 outcome;
  s32 index;
  u32 outcome_b;
  outcome = r2_fn_000ce01c(ctx_b);
  index = r2_fn_000d22fc(arg_c + 4);
  if (index == 1)
  {
    if (arg->f_14 < 1)
    {
      arg->f_70 = outcome;
    }
    outcome_b = arg->f_70;
  }
  else
  {
    outcome_b = arg->f_70;
  }
  outcome = r2_fn_000cc974(arg, outcome, outcome_b);
  arg->f_74 = outcome;
  index = r2_fn_b_000d2218(arg_c + 4, 0);
  if (((arg->f_24 == '\x01') && (0 < arg->f_10)) && (gt_fpu_cvt_s_w(index) < 0.0f))
  {
    outcome = r2_fn_a_000ccc80(arg->f_28, arg, ctx_b);
    if ((*ctx_b) == '\0')
    {
      status = arg->f_34;
    }
    else
    {
      index = r2_fn_a_000cc974(arg, outcome, arg->f_70);
      arg->f_78 = index;
      arg->f_194 = index + arg->f_194;
      status = arg->f_34;
    }
    if (status == '\x01')
    {
      if (arg->f_2c == 0)
      {
        r2_fn_a_000cc934(arg, arg_e, outcome);
        outcome_b = r2_fn_000ce01c(ctx_b);
        arg->f_140 = outcome_b;
        arg->f_70 = outcome;
      }
      else
      {
        arg->f_70 = outcome;
      }
    }
    else
    {
      arg->f_70 = outcome;
    }
    index = r2_fn_000cdf88(ctx_b, arg_d);
    if (((index != 0) && ((index = r2_fn_000d90e4(gt_ptr_from_u32(arg_c), arg_d), index == 0))) && ((arg->f_78_u32 < arg->f_7c) && ((arg->f_198 == '\0') && ((arg->f_7c = arg->f_78_u32, (-1) < arg_e)))))
    {
      index = 0;
      do
      {
        index = index + 1;
        arg->f_80 = arg->f_c0;
        arg = (((void *)( arg))) + 4;
      }
      while (index <= arg_e);
    }
  }
  return;
}
