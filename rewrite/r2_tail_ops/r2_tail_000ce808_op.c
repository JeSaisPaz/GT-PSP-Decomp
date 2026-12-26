/* GT PSP EBOOT 0x000ce808 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000ce808_op(GenObj_t12_arg0_4bcdf8 *arg, u32 arg_b, GenObj_t12_arg2_f09718 *ctx_c, u32 arg_d)
{
  GenFrame_000ce808 frame;
  s32 index;
  u32 outcome;
  void *ref;
  s32 index_b;
  u8 *base_ptr;
  outcome = 0;
  if (arg_d < arg->f_230)
  {
    r2_fn_c_000cddac((((void *)( arg))) + 0x2f8, (((void *)( arg))) + 0x22c);
    frame.f_2c = ctx_c->f_8;
    frame.f_34 = ctx_c->f_0;
    frame.f_30 = arg_d;
    r2_fn_b_000cddac((((void *)( arg))) + 0x22c, &frame.f_34);
    ref = (((void *)( arg))) + 0x238;
    for (index_b = 0; index = r2_fn_000d6880(arg_b), index_b <= index; index_b = index_b + 1)
    {
      outcome = ctx_c->f_0;
      base_ptr = (u8 *) r2_fn_c_000db13c(arg_b, outcome);
      frame.f_3c = *((u32 *) (void *) (base_ptr + (index_b * 4) + 0x80));
      frame.f_38 = ctx_c->f_8;
      frame.f_40 = outcome;
      r2_fn_000cddac(ref, &frame.f_40);
      ref = (((void *)( ref))) + 0xc;
    }

    outcome = 1;
  }
  return outcome;
}
