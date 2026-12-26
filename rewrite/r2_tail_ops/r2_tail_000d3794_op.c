/* GT PSP EBOOT 0x000d3794 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d3794_op(GenObj_t16_arg0_a20174 *arg, s32 arg_b)
{
  GenObj_t16_000d3794_tmp *item;
  u32 outcome;
  u32 outcome_b;
  u32 status;
  u64 outcome_c;
  s32 status_b;
  if (arg_b < 0)
  {
    arg_b = r2_fn_000d1e70((((void *)( arg))) + 4);
  }
  status_b = r2_fn_a_000d6a84(arg);
  outcome_b = 0;
  if (status_b == 0)
  {
    status_b = r2_fn_000d6ac4(arg);
    outcome_b = 1;
    if (status_b == 0)
    {
      if (arg->f_640 == 0)
      {
        outcome_b = arg->f_620;
      }
      else
      {
        status_b = r2_fn_000e1300(arg->f_640);
        if (status_b == 0)
        {
          return 0;
        }
        outcome_b = arg->f_620;
      }
      outcome = r2_fn_000d2358((((void *)( arg))) + 4);
      status_b = r2_fn_000cea74(outcome_b, outcome);
      if (status_b != 0)
      {
        arg_b = 0;
      }
      if ((arg->f_640 == 0) || ((item = ((void *)( GT_LOAD_P(void, arg->f_130_ptr))), item->f_a < 2)))
      {
        status_b = r2_fn_000d2358((((void *)( arg))) + 4);
        if (status_b == 2)
        {
          item = ((void *)( GT_LOAD_P(void, arg->f_130_ptr)));
        }
        else
        {
          r2_fn_000d87c0(arg, 1);
          item = ((void *)( GT_LOAD_P(void, arg->f_130_ptr)));
        }
      }
      else
      {
        arg_b = arg_b + 60000;
      }
      outcome_c = r2_fn_000d5c70(arg);
      status = (((u32)( outcome_c))) + arg_b;
      item->f_38 = status;
      item->f_3c = ((((u32)( (status < (((u32)( outcome_c))))))) + (((s32)( ((((u64)( outcome_c))) >> 0x20))))) + (arg_b >> 0x1f);
      item = ((void *)( GT_LOAD_P(void, arg->f_130_ptr)));
      item->f_40 = 0;
      item->f_44 = 0;
      arg->f_1d = 0;
      r2_fn_000d376c(arg, 0);
      outcome_b = 1;
    }
  }
  return outcome_b;
}
