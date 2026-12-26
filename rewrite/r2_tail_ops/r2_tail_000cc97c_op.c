/* GT PSP EBOOT 0x000cc97c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cc97c_op(GenObj_t04_arg0_893965 *arg, u32 arg_b)
{
  u32 outcome;
  outcome = r2_fn_a_000cc974(arg, arg_b, arg->f_70);
  arg->f_78 = outcome;
  return;
}
