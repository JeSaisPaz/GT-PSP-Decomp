/* GT PSP EBOOT 0x000d2b6c - adapted operation */
#include "r2_tail_ops.h"

u64 r2_tail_000d2b6c_op(GenObj_t08_arg0_5fd436 *arg, void *arg_b)
{
  s32 status;
  u32 outcome;
  void *ref;
  ref = (((void *)( arg))) + 4;
  if ((arg->f_640 == 0) || ((status = (u32) r2_fn_000e1218(arg->f_640), status != 0)))
  {
    r2_fn_000d0988(ref, arg_b);
    outcome = r2_fn_000d0cdc(ref);
    r2_fn_000d8974(arg, outcome);
    return r2_fn_000d1028(ref, (((void *)( GT_LOAD_P(void, arg->f_130_ptr)))) + 0x5c);
  }
  return status;
}
