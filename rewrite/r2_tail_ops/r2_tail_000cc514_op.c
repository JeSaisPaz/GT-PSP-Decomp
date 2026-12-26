/* GT PSP EBOOT 0x000cc514 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cc514_op(u32 *ctx)
{
  GenObj_t08_000cc514_ptr *item;
  s32 index;
  index = 0;
  item = ((void *)( ctx));
  do
  {
    index = index + 1;
    item->f_0 = 0;
    item->f_40 = 0;
    item = (((void *)( item))) + 4;
  }
  while (index != 0x10);
  r2_fn_000cc4f0((((void *)( ctx))) + 128);
  r2_fn_000cc4f0((((void *)( ctx))) + 136);
  r2_fn_000cc4f0((((void *)( ctx))) + 144);
  r2_fn_000cc4f0((((void *)( ctx))) + 152);
  return;
}
