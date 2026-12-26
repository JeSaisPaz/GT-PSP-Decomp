/* GT PSP EBOOT 0x000ab2f8 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC optimize ("O1")

void r2_tail_000ab2f8_op(GenObj_t03_arg0_a65bf8 *arg, s32 arg_b)
{
  r2_fn_000a745c(arg->f_10 + (arg_b * 0x440));
  return;
}
