/* GT PSP EBOOT 0x000b0108 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000b0108_op(GenObj_t10_arg0_b66264 *ctx, s32 arg_b, s32 arg_c)
{
  u32 *ref;
  u32 bit;
  if (arg_c == 0)
  {
    *(((u8 *) GT_LOAD_P(void, ctx->f_0)) + arg_b) = 0;
    return;
  }
  if (0 < arg_c)
  {
    bit = 0;
    if (arg_b < 0)
    {
      ref = (u32 *) (void *) (((u8 *) GT_LOAD_P(void, ctx->f_8)) + ((s32) (((~((u32) arg_b)) >> 5) * (-4))) - 4);
    }
    else
    {
      ref = (u32 *) (void *) (((u8 *) GT_LOAD_P(void, ctx->f_8)) + ((((u32) arg_b) >> 5) * 4));
      bit = ((u32) arg_b) & 0x1f;
    }
    *ref = (*ref) | (1u << bit);
  }
  return;
}
