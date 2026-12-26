/* GT PSP EBOOT 0x000cc9a8 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000cc9a8_op(GenObj_t04_arg0_eec452 *arg, s32 arg_b)
{
  GenObj_t04_000cc9a8_tmp *item;
  item = (((void *)( arg))) + (arg_b * 4);
  if (arg_b == 0)
  {
    return arg->f_c0;
  }
  return item->f_c0 - item->f_bc;
}
