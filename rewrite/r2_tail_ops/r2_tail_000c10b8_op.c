/* GT PSP EBOOT 0x000c10b8 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC optimize ("O1")

void r2_tail_000c10b8_op(GenObj_t03_arg0_cd63f9 *ctx, void *object2, u32 value3)
{
  ctx->f_4 = 0;
  ctx->f_0 = 0;
  r2_fn_000c1088(gt_u32_from_ptr(ctx), object2, value3);
  return;
}
