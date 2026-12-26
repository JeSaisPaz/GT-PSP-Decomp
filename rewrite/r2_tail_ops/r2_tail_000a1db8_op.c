/* GT PSP EBOOT 0x000a1db8 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000a1db8_op(GenObj_tail_arg0_c89c16 *ctx, u32 arg_b)
{
  s32 status;
  GenObj_tail_000a1db8_tmp2 *item;
  s64 status_b;
  status = r2_fn_000a179c(GT_LOAD_P(void, ctx->f_0_ptr), arg_b);
  if (status == 0)
  {
    r2_fn_000a1d50(gt_ptr_from_u32(ctx->f_0_u32));
    item = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
  }
  else
  {
    item = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
  }
  status_b = r2_fn_0012b95c(item->f_4c0, 0x1a, arg_b);
  if (status == 0)
  {
    r2_fn_000a1748(ctx->f_0);
  }
  return (u8) (status_b != (-1));
}
