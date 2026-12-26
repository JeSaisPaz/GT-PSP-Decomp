/* GT PSP EBOOT 0x000d3158 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d3158_op(GenObj_t13_arg0_8eb574 *arg, u32 arg_b_word)
{
  u8 arg_b = (u8) arg_b_word;
  GenObj_t13_000d3158_tmp *item;
  u32 slot;
  s32 status;
  status = r2_fn_a_000d5e58(arg);
  if (status == 0)
  {
    slot = 0;
  }
  else
  {
    status = r2_fn_a_000d60bc(arg);
    slot = 0;
    if (status != 0)
    {
      if (arg->f_640 == 0)
      {
        item = ((void *)( GT_LOAD_P(void, arg->f_130_ptr)));
      }
      else
        if (arg_b == 0)
      {
        r2_fn_000e0120(gt_ptr_from_u32(*((u32 *) (((void *) arg) + 0x640))));
        item = ((void *)( GT_LOAD_P(void, arg->f_130_ptr)));
      }
      else
      {
        item = ((void *)( GT_LOAD_P(void, arg->f_130_ptr)));
      }
      item->f_13 = arg_b ^ 1;
      status = r2_fn_a_000d6a84(arg);
      if (status == 0)
      {
        r2_fn_a_000d9b6c(arg, 0, 0, 0xffffffff);
        slot = 1;
      }
      else
      {
        r2_fn_a_000d2fd4(arg, 0, 0, 0xffffffff);
        slot = 1;
        arg->f_1f = 1;
      }
    }
  }
  return slot;
}
