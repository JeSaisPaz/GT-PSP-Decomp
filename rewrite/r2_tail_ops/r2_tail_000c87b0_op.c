/* GT PSP EBOOT 0x000c87b0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c87b0_op(GenObj_t08_arg0_d48ab3 *ctx, u32 lane)
{
  s32 ready;
  void *entry;
  s32 i;
  ready = r2_fn_000c7430(ctx, 0);
  if (ready == 0)
  {
    return;
  }
  for (i = 0; i < 4; i++)
  {
    entry = r2_fn_000c7360(i);
    r2_fn_000c8114(entry, lane, ctx->f_10, ctx->f_14);
  }
  return;
}
