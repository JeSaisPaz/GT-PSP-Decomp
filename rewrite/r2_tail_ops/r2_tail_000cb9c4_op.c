/* GT PSP EBOOT 0x000cb9c4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cb9c4_op(GenObj_t06_arg0_8f9d23 *arg)
{
  u32 outcome;
  if (arg->f_64 <= arg->f_c0)
  {
    outcome = r2_fn_000cb978(arg);
    outcome = r2_fn_000cb2cc(arg, arg->f_b4, outcome);
    arg->f_b4 = outcome;
    arg->f_d0 = GenAddF(arg->f_d0, arg->f_d4);
  }
  arg->f_d4 = GenBitsF32(((u32)( 0)));
  arg->f_b8 = 0;
  return;
}
