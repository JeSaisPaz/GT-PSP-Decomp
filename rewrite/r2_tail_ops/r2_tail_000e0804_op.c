/* GT PSP EBOOT 0x000e0804 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000e0804_op(GenObj_t04_arg0_682b06 *ctx, s32 arg_b)
{
  GenObj_t04_000e0804_tmp *item;
  r2_fn_003304e0(ctx->f_0 + 0x1c8);
  item = (((void *)( GT_LOAD_P(void, ctx->f_0_ptr)))) + (arg_b * 8);
  item->f_488 = 0;
  item->f_48c = 0;
  r2_fn_a_0033057c(ctx->f_0 + 0x1c8);
  return;
}
