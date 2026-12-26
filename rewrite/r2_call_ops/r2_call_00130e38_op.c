/* GT PSP EBOOT 0x00130e38 - adapted operation */
#include "r2_call_ops.h"

void r2_call_00130e38_op(s32 arg, s32 arg_b, void *arg_c)
{
  void *ref;
  s32 status;
  u32 row[4];
  if ((arg != (-1)) || (arg_b != (-1)))
  {
    ref = r2_fn_c_001323fc();
    status = r2_fn_00132584(ref, ((u64) (u32) (arg_b) << 32) | (u32) (arg), row);
    if (status != 0)
    {
      ref = r2_fn_c_001323fc();
      ref = r2_fn_a_001325f8(ref, ((u64) (u32) (arg_b) << 32) | (u32) (arg));
      r2_fn_00377b6c(arg_c, ref);
    }
  }
  return;
}
