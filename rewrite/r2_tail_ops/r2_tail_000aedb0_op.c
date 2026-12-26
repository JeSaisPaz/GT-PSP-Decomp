/* GT PSP EBOOT 0x000aedb0 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000aedb0_op(GenObj_t10_arg0_0fbeed *arg, u32 arg_b, u32 arg_c)
{
  u32 *ref;
  u32 outcome;
  u32 slot;
  if (((arg_b != 0xffffffff) && ((-1) < (((s32)( arg_b))))) && ((((s32)( arg_b))) < arg->f_2e0))
  {
    slot = 0;
    if ((((s32)( arg_b))) < 0)
    {
      ref = (((void *)( ((((void *)( GT_LOAD_P(void, arg->f_2f0_ptr)))) + ((s32) (((~arg_b) >> 5) * (-4))))))) - 4;
    }
    else
    {
      ref = (((void *)( GT_LOAD_P(void, arg->f_2f0_ptr)))) + ((arg_b >> 5) * 4);
      slot = arg_b & 0x1f;
    }
    if (((*ref) & (1 << slot)) != 0)
    {
      outcome = r2_fn_000b0f3c(arg->f_2dc + (arg_b * 0x400), arg_c);
      return outcome;
    }
  }
  return 0;
}
