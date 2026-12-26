/* GT PSP EBOOT 0x000e4920 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000e4920_op(GenObj_t11_arg0_0ea6e3 *arg, u32 arg_b_word)
{
  u8 arg_b = (u8) arg_b_word;
  u8 status;
  u32 slot;
  if (arg->f_2b4 == '\0')
  {
    return 0;
  }
  if (arg->f_4 != 1)
  {
    return 0;
  }
  if (arg->f_1c == 1)
  {
    if (GT_LOAD_P(GenObj_t11_GenObjNest_000e4920_1, arg->f_2e4) == 0)
      goto label_1;
    status = GT_LOAD_P(GenObj_t11_GenObjNest_000e4920_1, arg->f_2e4)->f_3;
  }
  else
  {
    status = arg->f_10;
  }
  if (status == '\0')
  {
    return 0;
  }
  label_1:
  slot = 1;

  if ((arg_b == '\0') && ((slot = 0, arg->f_2b7 == '\0')))
  {
    slot = 1;
  }
  return slot;
}
