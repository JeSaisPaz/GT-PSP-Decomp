/* GT PSP EBOOT 0x000d13fc - adapted operation */
#include "r2_tail_ops.h"

void *r2_tail_000d13fc_op(GenObj_t17_arg0_682b06 *ctx, u32 *ctx_b)
{
  u8 slot;
  s32 index;
  u32 slot_b;
  u32 slot_c;
  u32 slot_d;
  u8 *cursor;
  u32 slot_e;
  GenObj_t17_000d13fc_ptr *item;
  GenObj_t17_000d13fc_ptr2 *item_b;
  GenObj_t17_000d13fc_ptr3 *item_c;
  index = r2_fn_000d0800();
  if (0 < (index - 0x82))
  {
    r2_fn_00332018(ctx_b, 0, index);
  }
  item_c = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
  item_b = (((void *)( item_c))) + 0x60;
  item = ((void *)( ctx_b));
  if (((gt_ptr_misalign(item_c, 4) | gt_ptr_misalign(ctx_b, 4))) == 0)
  {
    do
    {
      slot_b = item_c->f_4;
      slot_c = item_c->f_8;
      slot_d = item_c->f_c;
      item->f_0 = item_c->f_0;
      item_c = (((void *)( item_c))) + 0x10;
      item->f_4 = slot_b;
      item->f_8 = slot_c;
      item->f_c = slot_d;
      item = (((void *)( item))) + 0x10;
    }
    while ((((void *)( item_c))) != item_b);
    cursor = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
  }
  else
  {
    do
    {
      slot_b = item_c->f_0;
      slot_c = item_c->f_4;
      slot_d = item_c->f_8;
      slot_e = item_c->f_c;
      item_c = (((void *)( item_c))) + 0x10;
      item->f_0 = slot_b;
      item->f_4 = slot_c;
      item->f_8 = slot_d;
      item->f_c = slot_e;
      item = (((void *)( item))) + 0x10;
    }
    while ((((void *)( item_c))) != item_b);
    cursor = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
  }
  item = (((void *)( ctx_b))) + 96;
  item_c = ((void *)( (cursor + 0x60)));
  if (((gt_ptr_misalign(item_c, 4) | gt_ptr_misalign(item, 4))) == 0)
  {
    do
    {
      slot_b = item_c->f_4;
      slot_c = item_c->f_8;
      slot_d = item_c->f_c;
      item->f_0 = item_c->f_0;
      item_c = (((void *)( item_c))) + 0x10;
      item_b = (((void *)( item))) + 16;
      item->f_4 = slot_b;
      item->f_8 = slot_c;
      item->f_c = slot_d;
      item = ((void *)( item_b));
    }
    while ((((void *)( item_c))) != (((void *)( (cursor + 0x80)))));
    slot = item_c->f_0_u8;
  }
  else
  {
    do
    {
      slot_b = item_c->f_0;
      slot_c = item_c->f_4;
      slot_d = item_c->f_8;
      slot_e = item_c->f_c;
      item_c = (((void *)( item_c))) + 16;
      item->f_0 = slot_b;
      item->f_4 = slot_c;
      item_b = (((void *)( item))) + 16;
      item->f_8 = slot_d;
      item->f_c = slot_e;
      item = ((void *)( item_b));
    }
    while ((((void *)( item_c))) != (((void *)( (cursor + 0x80)))));
    slot = item_c->f_0_u8;
  }
  item_b->f_0 = slot;
  item_b->f_1 = item_c->f_1;
  return ((u8 *) ctx_b) + index;
}
