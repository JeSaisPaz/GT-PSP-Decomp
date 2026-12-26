/* GT PSP EBOOT 0x000ca914 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000ca914_op(GenObj_t06_arg0_35b172 *arg)
{
  s32 status;
  u32 slot;
  status = r2_fn_a_000d5e58(GT_LOAD_P(GenObj_t06_GenObjNest_000ca914_1, arg->f_4));
  slot = 1;
  if ((status == 0) || (GT_LOAD_P(GenObj_t06_GenObjNest_000ca914_1, arg->f_4)->f_5b8 != '\0'))
  {
    slot = 0;
  }
  return slot;
}
