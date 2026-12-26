/* GT PSP EBOOT 0x000d3fb4 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d3fb4_op(GenObj_t07_arg0_4a082b *arg)
{
  s32 status;
  u32 slot;
  status = r2_fn_000d5fac(arg);
  slot = 0;
  if (status != 0)
  {
    status = r2_fn_000fa2a4(gt_ptr_from_u32(arg->f_14));
    slot = 1;
    if (status == 0)
    {
      slot = 0;
    }
  }
  return slot;
}
