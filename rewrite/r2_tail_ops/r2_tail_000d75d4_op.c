/* GT PSP EBOOT 0x000d75d4 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d75d4_op(GenObj_t12_arg0_602a0e *arg, s32 arg_b)
{
  GenObj_t12_000d75d4_tmp *item;
  u32 slot;
  u32 cnt;
  if (arg_b < 0)
  {
    slot = 0;
  }
  else
  {
    cnt = r2_fn_b_000d5f80(arg);
    if (((s32) (__INTPTR_TYPE__) arg_b) < ((s32) (__INTPTR_TYPE__) cnt))
    {
      item = (((void *)( GT_LOAD_P(void, arg->f_c0_ptr)))) + (arg_b * 0x2f8);
      if (item->f_c == 0)
      {
        slot = 0;
      }
      else
      {
        slot = 0;
        if (item->f_4 == 1)
        {
          slot = r2_fn_c_000e45e8(item) != 0;
        }
      }
    }
    else
    {
      slot = 0;
    }
  }
  return slot;
}
