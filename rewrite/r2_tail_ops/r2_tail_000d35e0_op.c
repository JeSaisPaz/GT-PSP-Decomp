/* GT PSP EBOOT 0x000d35e0 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d35e0_op(s32 arg, u32 value2)
{
  GenObj_t07_000d35e0_tmp *item;
  s32 status;
  item = r2_fn_b_000d5b9c(gt_ptr_from_u32(arg), value2);
  if (item->f_1c == 0)
  {
    status = r2_fn_000e45c4(item);
    if (status == 5)
    {
      r2_fn_003304e0(arg + 200);
      r2_fn_000e4a44(item, 3);
      r2_fn_a_0033057c(arg + 200);
      return 1;
    }
  }
  return 0;
}
