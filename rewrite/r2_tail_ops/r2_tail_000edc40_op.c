/* GT PSP EBOOT 0x000edc40 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000edc40_op(GenObj_t05_arg0_03cc66 *arg)
{
  s32 status;
  if ((GT_LOAD_P(GenObj_t05_GenObjNest_000edc40_1, arg->f_8)->f_9c4 == '\0') && ((status = r2_fn_000f21c0((((void *)( GT_LOAD_P(GenObj_t05_GenObjNest_000edc40_1, arg->f_8)))) + 0x844, 0x80), status != 0)))
  {
    GT_LOAD_P(GenObj_t05_GenObjNest_000edc40_1, arg->f_8)->f_9c4 = 1;
  }
  return;
}
