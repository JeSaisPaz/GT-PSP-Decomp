/* GT PSP EBOOT 0x000ca8b4 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000ca8b4_op(GenObj_t04_arg0_5f5451 *arg)
{
  s32 status;
  status = r2_fn_a_000d5f80(arg->f_4);
  return (u8) (status != 0);
}
