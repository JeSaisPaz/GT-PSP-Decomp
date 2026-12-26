/* GT PSP EBOOT 0x000e4688 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000e4688_op(GenObj_t05_arg0_c0a2be *arg)
{
  GenObj_t05_000e4688_tmp *item;
  if (((arg->f_2e4 != 0) && (arg->f_24 != 0)) && (arg->f_1c == 0))
  {
    item = r2_fn_000e3ea0(arg);
    item->f_5 = 1;
  }
  return;
}
