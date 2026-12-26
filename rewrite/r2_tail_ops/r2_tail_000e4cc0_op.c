/* GT PSP EBOOT 0x000e4cc0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000e4cc0_op(GenObj_t06_arg0_eb3e27 *arg)
{
  r2_fn_000cda90((((void *)( arg))) + 0x30);
  r2_fn_000cc7c0((((void *)( arg))) + 0x30);
  r2_fn_000cc514((((void *)( arg))) + 0x200);
  arg->f_17 = 1;
  arg->f_13 = 0;
  arg->f_14 = 0;
  arg->f_15 = 1;
  arg->f_16 = 0;
  return;
}
