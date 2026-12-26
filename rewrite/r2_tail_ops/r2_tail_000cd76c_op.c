/* GT PSP EBOOT 0x000cd76c - adapted operation */
#include "r2_tail_ops.h"

void *r2_tail_000cd76c_op(u32 *ctx, u32 *ctx_b)
{
  u32 *ref;
  s32 index;
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  GenObj_t15_000cd76c_ptr2 *item;
  u32 *ref_b;
  GenObj_t15_000cd76c_ptr4 *item_b;
  ref = ctx_b;
  ref_b = ctx;
  if (((gt_ptr_misalign(ctx, 4) | gt_ptr_misalign(ctx_b, 4))) == 0)
  {
    do
    {
      item_b = ((void *)( ref_b));
      item = ((void *)( ref));
      slot = item_b->f_4;
      slot_b = item_b->f_8;
      slot_c = item_b->f_c;
      item->f_0 = item_b->f_0;
      ref_b = (((void *)( item_b))) + 0x10;
      item->f_4 = slot;
      item->f_8 = slot_b;
      item->f_c = slot_c;
      ref = &item->f_10;
    }
    while (ref_b != ((((void *)( ctx))) + 448));
    slot = *ref_b;
    slot_b = item_b->f_14;
    item->f_18 = item_b->f_18;
    item->f_10 = slot;
    item->f_14 = slot_b;
  }
  else
  {
    do
    {
      item_b = ((void *)( ref_b));
      item = ((void *)( ref));
      slot = item_b->f_4;
      slot_b = item_b->f_8;
      slot_c = item_b->f_c;
      ref_b = (((void *)( item_b))) + 0x10;
      item->f_0 = item_b->f_0;
      item->f_4 = slot;
      item->f_8 = slot_b;
      item->f_c = slot_c;
      ref = &item->f_10;
    }
    while (ref_b != ((((void *)( ctx))) + 448));
    slot = item_b->f_14;
    slot_b = item_b->f_18;
    item->f_10 = *ref_b;
    item->f_14 = slot;
    item->f_18 = slot_b;
  }
  index = r2_fn_000cc6a4();
  return ((u8 *) ctx_b) + index;
}
