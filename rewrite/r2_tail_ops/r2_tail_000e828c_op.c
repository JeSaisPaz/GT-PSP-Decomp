/* GT PSP EBOOT 0x000e828c - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000e828c_op(s32 arg, void *arg_b, u32 arg_c, GenObj_t09_arg3_18e029 *arg_d)
{
  s32 outcome;
  s32 index;
  r2_fn_a_003304e0((((void *)( arg_d))) + 0xec);
  index = *(((s32 *)( ((((void *)( ((((void *)( arg_d))) + (arg * 4))))) + 0x5a8))));
  if (index != 0)
  {
    r2_fn_00332018(arg_b, 0, arg_c);
    outcome = 0x10;
    if (arg_c < 0x11)
    {
      outcome = arg_c - 1;
    }
    r2_fn_00378830(arg_b, index + 0xb, outcome);
  }
  return r2_fn_b_0033057c((((void *)( arg_d))) + 0xec);
}
