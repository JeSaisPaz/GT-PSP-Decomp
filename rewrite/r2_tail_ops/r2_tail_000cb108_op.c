/* GT PSP EBOOT 0x000cb108 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000cb108_op(GenObj_t05_arg0_26ab4f *ctx)
{
  GenObj_t05_000cb108_fval *item;
  u32 slot;
  item = r2_fn_a_000d6788(ctx->f_0, ctx->f_10);
  slot = 1;
  if ((item->f_14 != item->f_18) || (20.0f < GenSubF(item->f_c, item->f_0)))
  {
    slot = 0;
  }
  return slot;
}
