/* GT PSP EBOOT 0x000db180 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000db180_op(u32 arg)
{
  s32 status;
  u32 idx;
  GenObj_tailfin_000db180_tmp2 *outcome;
  idx = 0;
  while (1)
  {
    status = r2_fn_000d5f80(arg);
    if (((s32) (((u32) status))) <= ((s32) idx))
    {
      return 0x481907ff;
    }
    status = r2_fn_000d72c8(arg, idx);
    if (status != 0)
      break;
    idx = idx + 1;
  }

  outcome = ((GenObj_tailfin_000db180_tmp2 *)( r2_fn_c_000db13c(arg, idx)));
  return outcome->f_7c;
}
