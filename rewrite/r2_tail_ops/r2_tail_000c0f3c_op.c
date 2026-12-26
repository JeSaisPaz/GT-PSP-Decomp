/* GT PSP EBOOT 0x000c0f3c - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000c0f3c_op(GenObj_t05_arg0_9d3597 *arg, void *arg_b)
{
  GenFrame_000c0f3c frame;
  u32 outcome;
  r2_fn_000abaf0(frame.f_20);
  frame.f_1c = arg->f_10;
  outcome = r2_fn_000aafd4(frame.f_20, arg_b);
  r2_fn_000abb14(frame.f_20);
  return outcome;
}
