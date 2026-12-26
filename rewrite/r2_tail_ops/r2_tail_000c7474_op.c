/* GT PSP EBOOT 0x000c7474 - adapted operation */
#include "r2_tail_ops.h"

void *r2_tail_000c7474_op(u32 arg, u32 arg_b)
{
  GenObj_t05_000c7474_tmp *item;
  s32 index;
  (void) arg;
  index = 0;
  do
  {
    item = r2_fn_000c7360(index);
    index = index + 1;
    item->f_600 = arg_b;
  }
  while (index != 4);
  return item;
}
