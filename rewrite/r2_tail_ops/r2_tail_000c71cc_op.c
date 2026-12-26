/* GT PSP EBOOT 0x000c71cc - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c71cc_op(GenObj_t09_arg0_d4b104 *arg)
{
  void *ref;
  s32 index;
  float fvalue;
  float fvalue2;
  if (0 < arg->f_28)
  {
    index = 0;
    ref = ((void *)( GT_LOAD_P(void, arg->f_10_ptr)));
    while (1)
    {
      fvalue2 = r2_fn_a_000f9c78(ref, index);
      fvalue = r2_fn_a_000f9b9c(GT_LOAD_P(void, arg->f_10_ptr), index);
      r2_fn_000c6c4c(fvalue2, arg, index, 0);
      r2_fn_000c6c4c(fvalue, arg, index, 1);
      index = index + 1;
      if (arg->f_28 <= index)
        break;
      ref = ((void *)( GT_LOAD_P(void, arg->f_10_ptr)));
    }

  }
  return;
}
