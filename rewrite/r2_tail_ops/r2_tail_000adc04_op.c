/* GT PSP EBOOT 0x000adc04 - adapted operation */
#include "r2_tail_ops.h"

void *r2_tail_000adc04_op(GenObj_t08_arg0_58d6e1 *arg, void *arg_b)
{
  GenFrame_000adc04 frame;
  u32 outcome;
  outcome = r2_fn_000ad888(arg->f_2e0);
  r2_fn_00332018(arg_b, 0, outcome);
  GT_STORE_P(frame.f_20[0] , arg_b);
  r2_fn_003ace20(frame.f_20, (((void *)( arg))) + 0x329);
  frame.f_14 = arg->f_30c;
  frame.f_18 = arg->f_308;
  r2_fn_003ace4c(frame.f_20, &frame.f_18);
  r2_fn_000afd38((((void *)( arg))) + 0x310, frame.f_20);
  return gt_ptr_from_u32(r2_fn_003ace78(frame.f_20, (((void *)( arg))) + 0x32a));
}
