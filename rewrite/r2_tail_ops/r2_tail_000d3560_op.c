/* GT PSP EBOOT 0x000d3560 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d3560_op(u32 arg, u32 arg_b, void *arg_c)
{
  GenObj_tailfin_000d3560_tmp *item;
  u32 st;
  item = ((GenObj_tailfin_000d3560_tmp *)( r2_fn_000d5b9c(arg, arg_b)));
  if ((item->f_1c == 0) && ((st = r2_fn_000e45c4(item), (st - 3u) < 2u)))
  {
    r2_fn_000d2a50(arg, arg_b, arg_c);
    return;
  }
  return;
}
