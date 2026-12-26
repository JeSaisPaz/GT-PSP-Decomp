/* GT PSP EBOOT 0x000d1028 - adapted operation */
#include "r2_tail_ops.h"

void *r2_tail_000d1028_op(GenObj_t14_arg0_2ec340 *ctx, u32 *ctx_b)
{
  s32 index;
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  u32 slot_d;
  GenObj_t14_000d1028_ptr *item;
  u32 *ref;
  index = r2_fn_000d0808();
  if (0 < (index - 0x60))
  {
    r2_fn_00332018(ctx_b, 0, index);
  }
  ctx = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
  ref = (((void *)( ctx))) + 0x60;
  item = ((void *)( ctx_b));
  if (((gt_ptr_misalign(ctx, 4) | gt_ptr_misalign(ctx_b, 4))) == 0)
  {
    do
    {
      slot = ctx->f_4;
      slot_b = ctx->f_8;
      slot_c = ctx->f_c;
      item->f_0 = ctx->f_0;
      ctx = (((void *)( ctx))) + 0x10;
      item->f_4 = slot;
      item->f_8 = slot_b;
      item->f_c = slot_c;
      item = (((void *)( item))) + 0x10;
    }
    while ((((void *)( ctx))) != ref);
  }
  else
  {
    do
    {
      slot = ctx->f_0;
      slot_b = ctx->f_4;
      slot_c = ctx->f_8;
      slot_d = ctx->f_c;
      ctx = (((void *)( ctx))) + 0x10;
      item->f_0 = slot;
      item->f_4 = slot_b;
      item->f_8 = slot_c;
      item->f_c = slot_d;
      item = (((void *)( item))) + 0x10;
    }
    while ((((void *)( ctx))) != ref);
  }
  return ((u8 *) ctx_b) + index;
}
