/* GT PSP EBOOT 0x000da8d4 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000da8d4_op(GenObj_t13_arg0_1147d8 *arg, s32 arg_b)
{
  s32 status;
  u32 slot;
  GenObj_t13_000da8d4_tmp3 *item;
  u64 outcome;
  item = (((void *)( GT_LOAD_P(void, arg->f_c0_ptr)))) + (arg_b * 0x2f8);
  if (item->f_4 == 3)
  {
    slot = 0;
  }
  else
  {
    status = r2_fn_000da24c(arg, 0, 0);
    slot = 0;
    if (status != 0)
    {
      r2_fn_000d73cc(arg, arg_b);
      if ((arg->f_640 != 0) && (item->f_1c == 0))
      {
        r2_fn_000e06bc(GT_LOAD_P(void, arg->f_640_ptr), arg_b);
      }
      if (item->f_2b4 != '\0')
      {
        item->f_2c8 = 3;
        outcome = r2_fn_000d5c24(arg, 0, *((u32 *) (((void *) arg) + 0x90)), *((u32 *) (((void *) arg) + 0x94)));
        item->f_2d0 = outcome;
        item->f_2b4_u8 = 0;
      }
      r2_fn_a_000d5bbc(arg, 0, 0);
      slot = 1;
      if (arg->f_14c != 0)
      {
        r2_fn_000f4a20(arg->f_14c, arg_b);
        slot = 1;
      }
    }
  }
  return slot;
}
