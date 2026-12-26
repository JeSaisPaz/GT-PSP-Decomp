/* GT PSP EBOOT 0x000d97d8 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d97d8_op(GenObj_t10_arg0_8d20d6 *arg)
{
  u32 outcome;
  u32 outcome_b;
  s32 status;
  s32 index;
  s32 index_b;
  index_b = 0;
  index = 0;
  while (1)
  {
    status = r2_fn_b_000d5f80(arg);
    if (status <= index)
      break;
    outcome = r2_fn_000d236c((((void *)( arg))) + 4, index);
    outcome_b = r2_fn_000e45e8(gt_ptr_from_u32(arg->f_c0 + index_b));
    r2_fn_000d9144(arg, index, outcome, outcome_b, 0);
    index = index + 1;
    index_b = index_b + 0x2f8;
  }

  r2_fn_000e56f4(arg);
  return;
}
