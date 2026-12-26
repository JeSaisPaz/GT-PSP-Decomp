/* GT PSP EBOOT 0x000d5fb4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d5fb4_op(GenObj_t05_arg0_f7a1b5 *arg, void *arg_b)
{
  if (arg_b == 0)
  {
    arg_b = (((void *)( arg))) + 4;
  }
  if (arg->f_640 == 0)
  {
    return;
  }
  r2_fn_000e09e4(GT_LOAD_P(void, arg->f_640_ptr), arg_b);
  return;
}
