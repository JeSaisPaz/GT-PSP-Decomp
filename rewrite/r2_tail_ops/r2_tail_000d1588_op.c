/* GT PSP EBOOT 0x000d1588 - adapted operation */
#include "r2_tail_ops.h"

u8 *r2_tail_000d1588_op(GenObj_tailfin_arg0_682b06 *ctx, u32 *ctx_b)
{
  u8 slot;
  u32 slot_b;
  u8 *cursor;
  u32 slot_c;
  u32 slot_d;
  u32 slot_e;
  GenObj_tailfin_000d1588_ptr *item;
  GenObj_tailfin_000d1588_ptr2 *item_b;
  GenObj_tailfin_000d1588_ptr2 *item_c;
  GenObj_tailfin_000d1588_ptr *item_d;
  item_b = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
  item_c = (((GenObj_tailfin_000d1588_ptr2 *)(void *)(((u8 *)(ctx_b)) + (96))));
  item = ((void *)( ctx_b));
  if (((gt_ptr_misalign(ctx_b, 4) | gt_ptr_misalign(item_b, 4))) == 0)
  {
    do
    {
      slot_b = item->f_4;
      slot_c = item->f_8;
      slot_d = item->f_c;
      item_b->f_0 = item->f_0;
      item = (((void *)( item))) + 0x10;
      item_b->f_4 = slot_b;
      item_b->f_8 = slot_c;
      item_b->f_c = slot_d;
      item_b = (((void *)( item_b))) + 0x10;
    }
    while ((((void *)( item))) != item_c);
    cursor = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
  }
  else
  {
    do
    {
      slot_b = item->f_4;
      slot_c = item->f_8;
      slot_d = item->f_c;
      item_b->f_0 = item->f_0;
      item = (((void *)( item))) + 0x10;
      item_b->f_4 = slot_b;
      item_b->f_8 = slot_c;
      item_b->f_c = slot_d;
      item_b = (((void *)( item_b))) + 0x10;
    }
    while ((((void *)( item))) != item_c);
    cursor = ((void *)( GT_LOAD_P(void, ctx->f_0_ptr)));
  }
  item = ((void *)( (cursor + 0x60)));
  if (((gt_ptr_misalign(item_c, 4) | gt_ptr_misalign(item, 4))) == 0)
  {
    do
    {
      slot_b = item_c->f_4;
      slot_c = item_c->f_8;
      slot_d = item_c->f_c;
      item->f_0 = item_c->f_0;
      item_c = (((void *)( item_c))) + 0x10;
      item_b = (((void *)( item))) + 0x10;
      item->f_4 = slot_b;
      item->f_8 = slot_c;
      item->f_c = slot_d;
      item = ((void *)( item_b));
    }
    while (item_c != ((((void *)(((u8 *)(ctx_b)) + (128))))));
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
      item_c = (((GenObj_tailfin_000d1588_ptr2 *)(void *)(((u8 *)(item_c)) + (16))));
      item->f_0 = slot_b;
      item->f_4 = slot_c;
      item_b = (((GenObj_tailfin_000d1588_ptr2 *)(void *)(((u8 *)(item)) + (16))));
      item->f_8 = slot_d;
      item->f_c = slot_e;
      item = ((void *)( item_b));
    }
    while (item_c != ((((void *)(((u8 *)(ctx_b)) + (128))))));
    slot = item_c->f_0_u8;
  }
  item_b->f_0_u8 = slot;
  item_d = (((GenObj_tailfin_000d1588_ptr *)(void *)(((u8 *)(ctx_b)) + (0x82))));
  item_b->f_1 = item_c->f_1;
  item = (((void *)(((u8 *)(GT_LOAD_P(void, ctx->f_0_ptr))) + (0x82))));
  if (((gt_ptr_misalign(item_d, 4) | gt_ptr_misalign(item, 4))) == 0)
  {
    do
    {
      slot_b = item_d->f_4;
      slot_c = item_d->f_8;
      slot_d = item_d->f_c;
      item->f_0 = item_d->f_0;
      item_d = (((GenObj_tailfin_000d1588_ptr *)(void *)(((u8 *)(item_d)) + (16))));
      item_b = (((GenObj_tailfin_000d1588_ptr2 *)(void *)(((u8 *)(item)) + (16))));
      item->f_4 = slot_b;
      item->f_8 = slot_c;
      item->f_c = slot_d;
      item = ((void *)( item_b));
    }
    while ((((void *)( item_d))) != ((((u32 *)(void *)(((u8 *)(ctx_b)) + (0x112))))));
    item_b->f_0 = item_d->f_0;
  }
  else
  {
    do
    {
      slot_b = item_d->f_0;
      slot_c = item_d->f_4;
      slot_d = item_d->f_8;
      slot_e = item_d->f_c;
      item_d = (((GenObj_tailfin_000d1588_ptr *)(void *)(((u8 *)(item_d)) + (16))));
      item->f_0 = slot_b;
      item->f_4 = slot_c;
      item_b = (((GenObj_tailfin_000d1588_ptr2 *)(void *)(((u8 *)(item)) + (16))));
      item->f_8 = slot_d;
      item->f_c = slot_e;
      item = ((void *)( item_b));
    }
    while ((((void *)( item_d))) != ((((u32 *)(void *)(((u8 *)(ctx_b)) + (0x112))))));
    item_b->f_0 = item_d->f_0;
  }
  return ((u8 *) ctx_b) + r2_fn_s_000d07ec();
}
