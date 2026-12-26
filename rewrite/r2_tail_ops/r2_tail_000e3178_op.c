/* GT PSP EBOOT 0x000e3178 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000e3178_op(GenObj_t06_arg0_c0045c *arg)
{
  GenObj_t06_000e3178_tmp *item;
  u32 slot;
  slot = 0;
  if (arg->f_8 != 0)
  {
    item = r2_fn_c_000db13c(arg->f_8, arg->f_4);
    slot = item->f_14;
  }
  return slot;
}
