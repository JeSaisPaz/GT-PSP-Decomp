/* GT PSP EBOOT 0x000c1718 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000c1718_op(GenObj_t04_arg0_5f5451 *arg, u32 value2)
{
  s32 status;
  status = r2_fn_000c141c(arg->f_4, value2);
  return (u8) (status != 0);
}
