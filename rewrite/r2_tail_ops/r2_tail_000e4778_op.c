/* GT PSP EBOOT 0x000e4778 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000e4778_op(GenObj_t13_arg0_4c9ca2 *arg, s32 arg_b, u32 arg_c)
{
  GenObj_t13_000e4778_tmp *item;
  u32 slot;
  GenObj_t13_000e4778_tmp3 *item_b;
  slot = 0;
  if (arg->f_2b4 != '\0')
  {
    item_b = GT_LOAD_P(GenObj_t13_000e4778_tmp3, arg->f_2e4);
    if (item_b != 0)
    {
      item = r2_fn_000e3ea0(arg);
      if (item == 0)
      {
        return 0;
      }
      if (item->f_5 == '\0')
      {
        return 0;
      }
    }
    item = r2_fn_a_000e45c4(arg);
    slot = 0;
    if ((item != (((void *)( 3)))) && (arg->f_2c0 != arg_b))
    {
      arg->f_2c0 = arg_b;
      arg->f_2bc = arg_c;
      arg->f_2a0 = ((s8)( arg_c));
      arg->f_2a1 = ((s8)( arg_b));
      if (item_b == 0)
      {
        slot = 1;
      }
      else
        if (arg->f_1c == 0)
      {
        item_b->f_3d = ((s8)( arg_c));
        slot = 1;
        GT_LOAD_P(GenObj_t13_000e4778_tmp3, arg->f_2e4)->f_3e = ((s8)( arg_b));
      }
      else
      {
        slot = 1;
      }
    }
  }
  return slot;
}
