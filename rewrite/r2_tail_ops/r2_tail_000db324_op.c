/* GT PSP EBOOT 0x000db324 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000db324_op(GenObj_tailfin_arg0_3d2198 *arg, u32 arg_b, u32 arg_c_word)
{
  u8 arg_c = (u8) arg_c_word;
  GenObj_tailfin_000db324_tmp *item;
  u32 slot;
  s32 status;
  status = r2_fn_a_000d22fc((((void *)( arg))) + 4);
  if ((status == 1) && (arg_c != '\x01'))
  {
    slot = GT_LOAD_P(GenObj_tailfin_GenObjNest_000db324_1, arg->f_618)->f_230;
  }
  else
  {
    item = ((GenObj_tailfin_000db324_tmp *)( r2_fn_d_000db13c(arg, arg_b)));
    slot = item->f_7c;
  }
  return slot;
}
