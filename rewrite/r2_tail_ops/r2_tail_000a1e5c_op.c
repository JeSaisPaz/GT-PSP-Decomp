/* GT PSP EBOOT 0x000a1e5c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a1e5c_op(GenObj_tail_arg0_682b06 *ctx, void *arg_b)
{
  GenObj_tail_000a1e5c_tmp *item;
  s32 index;
  r2_fn_a_000a1d50(GT_LOAD_P(void, ctx->f_0_ptr), arg_b);
  r2_fn_00127f7c(arg_b, 9);
  item = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
  index = 0;
  while (1)
  {
    r2_fn_001284b8(arg_b, item->f_4c0, index, index + 100, 0xffffffff);
    if ((index + 1) == 9)
      break;
    item = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
    index = index + 1;
  }

  r2_fn_000a1748(ctx->f_0);
  return;
}
