/* GT PSP EBOOT 0x000d3d04 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_tail_000d3d04_op(GenObj_t11_arg0_100bfc *arg, s32 arg_b)
{
  GenObj_t11_000d3d04_tmp *item;
  u32 outcome;
  s32 status;
  s32 st_v;
  if ((arg_b < 0) || ((status = r2_fn_b_000d5f80(arg), status <= arg_b)))
  {
    label_1:
    outcome = 0;

  }
  else
  {
    item = (((void *)( GT_LOAD_P(GenObj_t11_000d3d04_tmp, arg->f_c0)))) + (arg_b * 0x2f8);
    if ((arg->f_640 != 0) && (item->f_1c == 1))
    {
      return 0;
    }
    if (((u8) item->f_2b4) == '\0')
    {
      if (item->f_2c8 != 1)
        goto label_1;
      st_v = item->f_1fc_s32;
    }
    else
    {
      st_v = item->f_1fc_s32;
    }
    if (st_v < 0)
    {
      if ((st_v < (-1)) && (st_v != (-3)))
        goto label_1;
    }
    else
    {
      r2_fn_000da8d4(arg, st_v);
    }
    outcome = r2_fn_a_000da8d4(arg, arg_b);
  }
  return outcome;
}
