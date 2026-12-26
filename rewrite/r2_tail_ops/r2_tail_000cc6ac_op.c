/* GT PSP EBOOT 0x000cc6ac - adapted operation */
#include "r2_tail_ops.h"

void *r2_tail_000cc6ac_op(GenObj_t16_arg0_f2c9c9 *ctx, u32 *ctx_b, u32 arg_c_word)
{
  u8 arg_c = (u8) arg_c_word;
  u32 *ref;
  s32 index;
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  u32 *ref_b;
  GenObj_t16_000cc6ac_ptr3 *item;
  GenObj_t16_000cc6ac_ptr4 *item_b;
  ref_b = ctx_b;
  ref = ((void *)( ctx));
  if (((gt_ptr_misalign(ctx_b, 4) | gt_ptr_misalign(ctx, 4))) == 0)
  {
    do
    {
      item_b = ((void *)( ref));
      item = ((void *)( ref_b));
      slot = item->f_4;
      slot_b = item->f_8;
      slot_c = item->f_c;
      item_b->f_0 = item->f_0;
      ref_b = (((void *)( item))) + 0x10;
      item_b->f_4 = slot;
      item_b->f_8 = slot_b;
      item_b->f_c = slot_c;
      ref = &item_b->f_10;
    }
    while (ref_b != ((((void *)( ctx_b))) + 448));
    slot = *ref_b;
    slot_b = item->f_14;
    item_b->f_18 = item->f_18;
    item_b->f_10 = slot;
    item_b->f_14 = slot_b;
  }
  else
  {
    do
    {
      item_b = ((void *)( ref));
      item = ((void *)( ref_b));
      slot = item->f_4;
      slot_b = item->f_8;
      slot_c = item->f_c;
      item_b->f_0 = item->f_0;
      ref_b = (((void *)( item))) + 0x10;
      item_b->f_4 = slot;
      item_b->f_8 = slot_b;
      item_b->f_c = slot_c;
      ref = &item_b->f_10;
    }
    while (ref_b != ((((void *)( ctx_b))) + 448));
    slot_b = item->f_14;
    slot = item->f_18;
    item_b->f_10 = *ref_b;
    item_b->f_18 = slot;
    item_b->f_14 = slot_b;
  }
  if (arg_c == '\x01')
  {
    ctx->f_78 = 0x481907ff;
    ctx->f_18 = 1;
    ctx->f_10 = 0;
    ctx->f_14 = 1;
  }
  index = r2_fn_000cc6a4();
  return ((u8 *) ctx_b) + index;
}
