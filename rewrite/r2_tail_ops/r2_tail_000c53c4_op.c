/* GT PSP EBOOT 0x000c53c4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c53c4_op(GenObj_t12_arg0_56874f *arg, void *arg_b)
{
  s32 outcome;
  GenObj_t12_000c53c4_tmp2 *item;
  s32 index;
  s32 value2;
  index = 0;
  item = ((void *)( arg));
  do
  {
    outcome = r2_fn_a_000d2218(arg_b, index);
    item->f_c4 = gt_fpu_cvt_s_w(outcome);
    item = (((void *)( item))) + 0x84;
    if (index == 0)
    {
      if (0.0f <= arg->f_c4)
      {
        r2_fn_000c45e4(arg->f_c4, arg, (((void *)( arg))) + 0x44, 1);
        r2_fn_000c45e4(arg->f_c4, arg, (((void *)( arg))) + 0x84, 0);
      }
    }
    index = index + 1;
  }
  while (index != 4);
  value2 = r2_fn_a_000d2218(arg_b, 0);
  if (((-1) < value2) && ((value2 = r2_fn_a_000d2218(arg_b, 1), (-1) < value2)))
  {
    value2 = r2_fn_a_000d2218(arg_b, 0);
    index = r2_fn_a_000d2218(arg_b, 1);
    r2_fn_000c4ae8((float) value2, (float) index, arg);
    return;
  }
  value2 = r2_fn_a_000d2218(arg_b, 0);
  if (value2 < 0)
  {
    return;
  }
  value2 = r2_fn_a_000d2218(arg_b, 0);
  r2_fn_000c5088((float) value2, arg);
  return;
}
