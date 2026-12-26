/* GT PSP EBOOT 0x000ec534 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ec534_op(GenObj_tailfin_arg0_000904 *arg, s32 arg_b)
{
  if ((-1) < arg_b)
  {
    if (arg_b < GT_LOAD_P(GenObj_tailfin_GenObjNest_000ec534_1, arg->f_cc)->f_4)
    {
      r2_fn_000ed2e0(GT_LOAD_P(GenObj_tailfin_GenObjNest_000ec534_1, arg->f_cc)->f_0 + (arg_b * 0x54));
      r2_fn_000ecf08(GT_LOAD_P(GenObj_tailfin_GenObjNest_000ec534_1, arg->f_cc)->f_8 + (arg_b * 8));
      return;
    }
  }
  return;
}
