/* GT PSP EBOOT 0x000d61c8 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000d61c8_op(GenObj_t12_arg0_ea430b *arg, u32 arg_b)
{
  u16 *ref;
  s32 status;
  u16 *ref_b;
  s32 status_b;
  s32 index;
  if ((((s32)( arg_b))) < 0)
  {
    label_1:
    status_b = -1;

  }
  else
  {
    status = r2_fn_b_000d5f80(arg);
    status_b = -1;
    if (((((s32)( arg_b))) < status) && ((status_b = -1, 0 < status)))
    {
      ref_b = GT_LOAD_P(void, arg->f_138);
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
