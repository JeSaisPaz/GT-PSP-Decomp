/* GT PSP EBOOT 0x000e8a54 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000e8a54_op(GenObj_t05_arg0_eb65f3 *arg, s32 arg_b)
{
  if (GT_LOAD_P(GenObj_t05_GenObjNest_000e8a54_1, arg->f_11c) != 0)
  {
    *(((u16 *)( ((((void *)( GT_LOAD_P(GenObj_t05_GenObjNest_000e8a54_1, arg->f_11c)))) + (arg_b * 2))))) = 0xffff;
    GT_LOAD_P(GenObj_t05_GenObjNest_000e8a54_1, arg->f_11c)->f_1a = 0;
  }
  *(((u8 *)( ((((void *)( ((((void *)( arg))) + arg_b)))) + 0x4b8)))) = 0;
  return;
}
