/* GT PSP EBOOT 0x000c2304 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000c2304_op(GenObj_t04_arg0_1f206f *arg, GenObj_t04_arg1_a2d9df *ctx_b)
{
  u8 outcome;
  arg->f_4 = ctx_b->f_8;
  arg->f_8 = ctx_b->f_0;
  outcome = r2_fn_000c1bf0(arg, GT_LOAD_P(s32, ctx_b->f_4), ctx_b->f_c, GT_LOAD_P(s32, ctx_b->f_10));
  arg->f_14 = outcome;
  return outcome;
}
