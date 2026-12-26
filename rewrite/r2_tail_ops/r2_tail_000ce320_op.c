/* GT PSP EBOOT 0x000ce320 - adapted operation */
#include "r2_tail_ops.h"

u8 *r2_tail_000ce320_op(GenObj_t17_arg0_429c0f *ctx, GenObj_t17_arg1_757d41 *ctx_b)
{
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  u32 slot_d;
  GenObj_t17_000ce320_ptr2 *item;
  GenObj_t17_000ce320_ptr2 *item_b;
  GenObj_t17_000ce320_ptr2 *item_c;
  ctx_b->f_0 = ctx->f_0;
  item_c = (((void *)( ctx_b))) + 9;
  item_b = (((void *)( ctx))) + 0xc;
  ctx_b->f_1 = ctx->f_4;
  item = (((void *)( ctx))) + 0xcc;
  ctx_b->f_5 = ctx->f_8;
  if (((gt_ptr_misalign(item_b, 4) | gt_ptr_misalign(item_c, 4))) == 0)
  {
    do
    {
      slot = item_b->f_4;
      slot_b = item_b->f_8;
      slot_c = item_b->f_c;
      item_c->f_0 = item_b->f_0;
      item_b = (((void *)( item_b))) + 0x10;
      item_c->f_4 = slot;
      item_c->f_8 = slot_b;
      item_c->f_c = slot_c;
      item_c = (((void *)( item_c))) + 0x10;
    }
    while (item_b != item);
  }
  else
  {
    do
    {
      slot = item_b->f_0;
      slot_b = item_b->f_4;
      slot_c = item_b->f_8;
      slot_d = item_b->f_c;
      item_b = (((void *)( item_b))) + 0x10;
      item_c->f_0 = slot;
      item_c->f_4 = slot_b;
      item_c->f_8 = slot_c;
      item_c->f_c = slot_d;
      item_c = (((void *)( item_c))) + 16;
    }
    while (item_b != item);
  }
  item_c = (((void *)( ctx_b))) + 0xc9;
  if (((gt_ptr_misalign(item, 4) | gt_ptr_misalign(item_c, 4))) == 0)
  {
    do
    {
      slot = item->f_4;
      slot_b = item->f_8;
      slot_c = item->f_c;
      item_c->f_0 = item->f_0;
      item = (((void *)( item))) + 16;
      item_c->f_4 = slot;
      item_c->f_8 = slot_b;
      item_c->f_c = slot_c;
      item_c = (((void *)( item_c))) + 16;
    }
    while (item != ((((void *)( ctx))) + 0x10c));
  }
  else
  {
    do
    {
      slot = item->f_0;
      slot_b = item->f_4;
      slot_c = item->f_8;
      slot_d = item->f_c;
      item = (((void *)( item))) + 16;
      item_c->f_0 = slot;
      item_c->f_4 = slot_b;
      item_c->f_8 = slot_c;
      item_c->f_c = slot_d;
      item_c = (((void *)( item_c))) + 16;
    }
    while (item != ((((void *)( ctx))) + 0x10c));
  }
  item_c = (((void *)( ctx_b))) + 0x109;
  item = (((void *)( ctx))) + 0x14c;
  if (((gt_ptr_misalign(item, 4) | gt_ptr_misalign(item_c, 4))) == 0)
  {
    do
    {
      slot = item->f_4;
      slot_b = item->f_8;
      slot_c = item->f_c;
      item_c->f_0 = item->f_0;
      item = (((void *)( item))) + 16;
      item_c->f_4 = slot;
      item_c->f_8 = slot_b;
      item_c->f_c = slot_c;
      item_c = (((void *)( item_c))) + 0x10;
    }
    while (item != ((((void *)( ctx))) + 0x20c));
    slot = ctx->f_20c;
  }
  else
  {
    do
    {
      slot = item->f_0;
      slot_b = item->f_4;
      slot_c = item->f_8;
      slot_d = item->f_c;
      item = (((void *)( item))) + 0x10;
      item_c->f_0 = slot;
      item_c->f_4 = slot_b;
      item_c->f_8 = slot_c;
      item_c->f_c = slot_d;
      item_c = (((void *)( item_c))) + 0x10;
    }
    while ((((void *)( item))) != (((void *)( ctx))) + 0x20c);
    slot = ctx->f_20c;
  }
  slot_b = ctx->f_210;
  slot_c = ctx->f_214;
  ctx_b->f_1c9 = slot;
  ctx_b->f_1cd = slot_b;
  ctx_b->f_1d1 = slot_c;
  ctx_b->f_1d5 = ctx->f_218;
  slot_b = ctx->f_228;
  slot = ctx->f_224;
  ctx_b->f_1d9 = ctx->f_220;
  ctx_b->f_1dd = slot;
  ctx_b->f_1e1 = slot_b;
  slot = ctx->f_308;
  slot_c = ctx->f_310;
  slot_b = ctx->f_30c;
  ctx_b->f_1e5 = ctx->f_304;
  ctx_b->f_1e9 = slot;
  ctx_b->f_1ed = slot_b;
  ctx_b->f_1f1 = slot_c;
  return ((void *)( (((GenObj_t17_arg1_757d41 *) ((void *) ctx_b + 0x1f5)))));
}
