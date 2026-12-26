/* GT PSP EBOOT 0x000da5f4 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000da5f4_op(GenObj_t12_arg0_5d9c91 *arg)
{
  s32 status;
  s32 index;
  s32 outcome;
  s32 index_b;
  s32 index_c;
  r2_fn_000da24c(arg, 1, 0);
  status = r2_fn_b_000d5f80(arg);
  if (0 < status)
  {
    index_b = 0;
    index = arg->f_c4;
    while (1)
    {
      index_c = GenSrem(index_b + index, status);
      index_b = index_b + 1;
      outcome = arg->f_c0 + (index_c * 0x2f8);
      index = r2_fn_000e3f6c(outcome);
      if ((index == 0) && ((arg->f_640 == 0) || ((index = r2_fn_a_000e0b48(GT_LOAD_P(void, arg->f_640_ptr), index_c), index == 0))))
      {
        r2_fn_000e4a84(outcome, 0);
        r2_fn_000e3f1c(outcome);
        arg->f_c4 = GenSrem(index_c + 1, status);
        goto label_1;
      }
      if (status == index_b)
        break;
      index = arg->f_c4;
    }

  }
  index_c = -1;
  label_1:
  r2_fn_000d5bbc(arg, 0, 0);

  return index_c;
}
