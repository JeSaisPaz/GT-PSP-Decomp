/* GT PSP EBOOT 0x000e5614 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000e5614_op(GenObj_t11_arg0_d70e03 *arg)
{
  s32 index;
  u32 outcome;
  s32 status;
  index = r2_fn_a_000d22fc((((void *)( arg))) + 4);
  if ((index == 0) || ((index = r2_fn_b_000d22fc((((void *)( arg))) + 4, 2), index == 4)))
  {
    r2_fn_000e5520(arg, 2);
    r2_fn_000e5520(arg, 1);
    r2_fn_000e5520(arg, 4);
    r2_fn_000e5520(arg, 5);
  }
  else
  {
    r2_fn_000e5520(arg, 3);
  }
  r2_fn_000e5520(arg, 0);
  index = 0;
  while (1)
  {
    status = r2_fn_b_000d5f80(arg);
    if (status <= index)
      break;
    outcome = r2_fn_000d6788(arg, *(((u16 *)( ((((void *)( GT_LOAD_P(void, arg->f_138_ptr)))) + (index * 2))))));
    r2_fn_000cc924(outcome, index);
    index = index + 1;
  }

  return;
}
