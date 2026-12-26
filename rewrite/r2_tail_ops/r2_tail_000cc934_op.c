/* GT PSP EBOOT 0x000cc934 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cc934_op(GenObj_t08_arg0_d48ccb *arg, s32 arg_b, s32 arg_c)
{
  u32 index;
  GenObj_t08_000cc934_tmp2 *item;
  item = (((void *)( arg))) + (arg_b * 4);
  index = arg_c - arg->f_70;
  item->f_100 = arg_c;
  item->f_c0 = index;
  if (0 < arg_b)
  {
    index = index - item->f_bc;
  }
  if (index < item->f_144)
  {
    item->f_144 = index;
  }
  return;
}
