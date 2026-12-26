/* GT PSP EBOOT 0x000c73a4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c73a4_op(void)
{
  GenObj_t05_000c73a4_tmp *item;
  s32 index;
  index = 0;
  do
  {
    item = r2_fn_000c7360(index);
    index = index + 1;
    item->f_634 = 1;
  }
  while (index != 4);
  return;
}
