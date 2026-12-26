/* GT PSP EBOOT 0x000e0dfc - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

u32 r2_tail_000e0dfc_op(GenObj_t11_arg0_682b06 *ctx, s32 *ctx_b, GenObj_t11_arg2_cd63f9 *ctx_c, s32 *ctx_d, u32 *ctx_e)
{
  u32 *ref;
  u32 slot;
  s32 index;
  GenObj_t11_000e0dfc_tmp3 *item;
  void *cursor;
  item = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
  r2_fn_a_003304e0((((void *)( item))) + 0x1c8);
  cursor = &item->f_178;
  *ctx_b = ((s32)( item->f_178));
  index = 0;
  slot = item->f_184;
  ctx_c->f_0 = item->f_180;
  ctx_c->f_4 = slot;
  *ctx_d = ((s32)( item->f_17a));
  do
  {
    ref = cursor + 0x10;
    index = index + 1;
    cursor = cursor + 4;
    *ctx_e = *ref;
    ctx_e = (((void *)( ctx_e))) + 4;
  }
  while (index != 0x10);
  r2_fn_a_0033057c(ctx->f_0 + 0x1c8);
  return (u8) ((*ctx_b) != (-1));
}
