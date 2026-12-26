/* GT PSP EBOOT 0x000d73cc - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d73cc_op(GenObj_t10_arg0_83562d *arg, s32 arg_b)
{
  s32 status;
  s32 status_b;
  s32 index;
  GenObj_t10_000d73cc_tmp4 *item;
  s32 outcome;
  s32 index_b;
  item = (((void *)( arg))) + (arg_b * 8);
  index = arg->f_c0;
  item->f_5c = 0;
  outcome = index + (arg_b * 0x2f8);
  item->f_58 = 0;
  index_b = r2_fn_000e3f14(outcome);
  if (index_b == (-1))
  {
    return;
  }
  status = r2_fn_b_000d5f80(arg);
  status_b = r2_fn_000d6a8c(arg);
  if (status_b < status)
  {
    *(((u8 *)( ((((void *)( (index_b + GT_LOAD_P(void, arg->f_130_ptr))))) + 0x50)))) = 0xff;
  }
  r2_fn_000e3ebc(outcome, 0xffffffff);
  return;
}
