/* GT PSP EBOOT 0x000d1108 - adapted operation */
#include "r2_tail_ops.h"

void *r2_tail_000d1108_op(GenObj_t13_arg0_2ec340 *ctx, u32 *ctx_b)
{
  s32 index;
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  GenObj_t13_000d1108_ptr *item;
  ctx = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
  item = ((void *)( ctx_b));
  if (((gt_ptr_misalign(ctx_b, 4) | gt_ptr_misalign(ctx, 4))) == 0)
  {
    do
    {
      slot = item->f_4;
      slot_b = item->f_8;
      slot_c = item->f_c;
      ctx->f_0 = item->f_0;
      item = (((void *)( item))) + 0x10;
      ctx->f_4 = slot;
      ctx->f_8 = slot_b;
      ctx->f_c = slot_c;
      ctx = (((void *)( ctx))) + 0x10;
    }
    while (item != ((((void *)( ctx_b))) + 96));
  }
  else
  {
    do
    {
      slot = item->f_4;
      slot_b = item->f_8;
      slot_c = item->f_c;
      ctx->f_0 = item->f_0;
      item = (((void *)( item))) + 0x10;
      ctx->f_4 = slot;
      ctx->f_8 = slot_b;
      ctx->f_c = slot_c;
      ctx = (((void *)( ctx))) + 0x10;
    }
    while (item != ((((void *)( ctx_b))) + 96));
  }
  index = r2_fn_000d0808();
  return ((u8 *) ctx_b) + index;
}
