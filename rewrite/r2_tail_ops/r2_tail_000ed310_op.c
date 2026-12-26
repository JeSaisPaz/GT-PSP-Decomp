/* GT PSP EBOOT 0x000ed310 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ed310_op(GenObj_t08_arg0_acbcb5 *arg)
{
  GenObj_t08_000ed310_ptr *item;
  s32 index;
  item = ((void *)( (&arg->f_4)));
  index = 2;
  do
  {
    index = index - 1;
    item->f_0 = 0;
    item->f_4 = 0;
    item = (((void *)( item))) + 8;
  }
  while (index != 0);
  r2_fn_000ecfbc((((void *)( arg))) + 0x14);
  r2_fn_000ed308(arg);
  return;
}
