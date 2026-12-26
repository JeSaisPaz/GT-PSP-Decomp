/* GT PSP EBOOT 0x000edc98 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000edc98_op(GenObj_t04_arg0_53e4f1 *arg)
{
  if (GT_LOAD_P(GenObj_t04_GenObjNest_000edc98_1, arg->f_8)->f_9c4 == '\0')
  {
    return;
  }
  GT_LOAD_P(GenObj_t04_GenObjNest_000edc98_1, arg->f_8)->f_9c4 = 0;
  r2_fn_000f20dc((((void *)( GT_LOAD_P(GenObj_t04_GenObjNest_000edc98_1, arg->f_8)))) + 0x844);
  return;
}
