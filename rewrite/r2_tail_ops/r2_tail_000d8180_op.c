/* GT PSP EBOOT 0x000d8180 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d8180_op(GenObj_t09_arg0_c5dca6 *arg, s32 arg_b, s32 arg_c, s32 arg_d)
{
  s8 index;
  GenObj_t09_000d8180_tmp *item;
  item = (((void *)( arg))) + arg_b;
  if (arg_d == (-1))
  {
    arg_d = arg_b;
  }
  if (item->f_58 != arg_c)
  {
    index = item->f_54;
    arg = (((void *)( arg))) + index;
    if (arg_d != index)
    {
      arg->f_54 = index;
      arg->f_58 = 0;
      item->f_54 = ((s8)( arg_d));
    }
    item->f_58 = ((s8)( arg_c));
  }
  return;
}
