/* GT PSP EBOOT 0x000e07b4 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000e07b4_op(GenObj_t04_arg0_682b06 *ctx, s32 arg_b)
{
  s8 slot;
  r2_fn_003304e0(ctx->f_0 + 0x1c8);
  slot = *(((s8 *)( ((((void *)( ((((void *)( GT_LOAD_P(void, ctx->f_0_ptr)))) + arg_b)))) + 0x4b0))));
  r2_fn_a_0033057c(ctx->f_0 + 0x1c8);
  return ((s32)( slot));
}
