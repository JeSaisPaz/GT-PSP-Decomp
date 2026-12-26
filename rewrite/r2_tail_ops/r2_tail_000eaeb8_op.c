/* GT PSP EBOOT 0x000eaeb8 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000eaeb8_op(GenObj_t09_arg0_fc5cb8 *arg)
{
  void *ref;
  s32 index;
  index = 0;
  r2_fn_a_003304e0((((void *)( arg))) + 8);
  ref = ((void *)( GT_LOAD_P(void, arg->f_4_ptr)));
  while (1)
  {
    ref = (((void *)( ref))) + index;
    index = index + 0x90;
    r2_fn_000ead18(ref);
    if (index == 0x240)
      break;
    ref = ((void *)( GT_LOAD_P(void, arg->f_4_ptr)));
  }

  r2_fn_b_0033057c((((void *)( arg))) + 8);
  return;
}
