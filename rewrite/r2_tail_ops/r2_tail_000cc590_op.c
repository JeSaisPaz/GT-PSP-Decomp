/* GT PSP EBOOT 0x000cc590 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cc590_op(u32 *ctx)
{
  GenObj_t06_000cc590_ptr *item;
  s32 index;
  index = 0;
  item = ((void *)( ctx));
  do
  {
    index = index + 1;
    item->f_40 = item->f_0;
    item = (((void *)( item))) + 4;
  }
  while (index != 0x10);
  r2_fn_000cc4fc((((void *)( ctx))) + 144, (((void *)( ctx))) + 136);
  return;
}
