/* GT PSP EBOOT 0x000ab9f4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ab9f4_op(GenObj_t07_arg0_79ffa1 *arg)
{
  s32 index;
  s32 status;
  if ((arg->f_8 != 0) && (arg->f_c != 0))
  {
    status = arg->f_14;
    index = 0;
    while (status != 0)
    {
      status = r2_fn_000ab3c8(arg, index);
      index = index + 1;
    }

  }
  return;
}
