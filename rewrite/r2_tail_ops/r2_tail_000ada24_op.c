/* GT PSP EBOOT 0x000ada24 - adapted operation */
#include "r2_tail_ops.h"

void *r2_tail_000ada24_op(GenObj_t07_arg0_df79d0 *arg, u32 arg_b)
{
  GenFrame_000ada24 frame;
  frame.f_20[0] = arg_b;
  r2_fn_003acea4(frame.f_20, (((void *)( arg))) + 0x329);
  r2_fn_003aced0(frame.f_20, &frame.f_18);
  arg->f_308 = frame.f_18;
  arg->f_30c = frame.f_14;
  r2_fn_000b0178((((void *)( arg))) + 0x310, frame.f_20);
  return gt_ptr_from_u32(r2_fn_003acefc(frame.f_20, (((void *)( arg))) + 0x32a));
}
