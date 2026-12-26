/* GT PSP EBOOT 0x000d7118 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000d7118_op(GenObj_t12_arg0_bc1886 *arg, s32 arg_b)
{
  s16 *ref;
  s32 status;
  s16 *ref_b;
  s32 status_b;
  s32 index;
  if (arg_b < 0)
  {
    label_1:
    status_b = -1;

  }
  else
  {
    status = r2_fn_b_000d5f80(arg);
    status_b = -1;
    if ((arg_b < status) && ((status_b = -1, 0 < status)))
    {
      ref_b = GT_LOAD_P(void, arg->f_140);
      status_b = 0;
      index = 0;
      if (arg_b != (*ref_b))
      {
        do
        {
          status_b = index + 1;
          if (status_b == status)
            goto label_1;
          ref = (((void *)( ref_b))) + 2;
          ref_b = (((void *)( ref_b))) + 2;
          index = status_b;
        }
        while (arg_b != (*ref));
      }
    }
  }
  return status_b;
}
