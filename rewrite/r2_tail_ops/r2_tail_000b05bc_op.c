/* GT PSP EBOOT 0x000b05bc - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000b05bc_op(GenObj_t04_arg0_3b6d12 *arg)
{
  if (GT_LOAD_P(GenObj_t04_GenObjNest_000b05bc_1, arg->f_c)->f_3 == '\x04')
  {
    return;
  }
  r2_fn_000bf6e4((((void *)( arg))) + 4);
  return;
}
