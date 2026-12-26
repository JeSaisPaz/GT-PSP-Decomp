/* GT PSP EBOOT 0x000ce098 - adapted operation */
#include "r2_tail_ops.h"

u8 *r2_tail_000ce098_op(GenObj_t17_arg0_429c0f *ctx, GenObj_t17_arg1_757d41 *ctx_b)
{
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  GenObj_t17_000ce098_ptr2 *item;
  GenObj_t17_000ce098_ptr2 *item_b;
  ctx->f_0 = ctx_b->f_0;
  item_b = (((void *)( ctx_b))) + 9;
  item = (((void *)( ctx))) + 0xc;
  ctx->f_4 = ctx_b->f_1;
  ctx->f_8 = ctx_b->f_5;
  if (((gt_ptr_misalign(item_b, 4) | gt_ptr_misalign(item, 4))) == 0)
  {
    do
    {
      slot = item_b->f_4;
      slot_b = item_b->f_8;
      slot_c = item_b->f_c;
      item->f_0 = item_b->f_0;
      item_b = (((void *)( item_b))) + 0x10;
      item->f_4 = slot;
      item->f_8 = slot_b;
      item->f_c = slot_c;
      item = (((void *)( item))) + 0x10;
    }
    while (item_b != ((((void *)( ctx_b))) + 0xc9));
  }
  else
  {
    do
    {
      slot = item_b->f_4;
      slot_b = item_b->f_8;
      slot_c = item_b->f_c;
      item->f_0 = item_b->f_0;
      item_b = (((void *)( item_b))) + 16;
      item->f_4 = slot;
      item->f_8 = slot_b;
      item->f_c = slot_c;
      item = (((void *)( item))) + 16;
    }
    while (item_b != ((((void *)( ctx_b))) + 0xc9));
  }
  item_b = (((void *)( ctx_b))) + 0xc9;
  item = (((void *)( ctx))) + 0xcc;
  if (((gt_ptr_misalign(item_b, 4) | gt_ptr_misalign(item, 4))) == 0)
  {
    do
    {
      slot = item_b->f_4;
      slot_b = item_b->f_8;
      slot_c = item_b->f_c;
      item->f_0 = item_b->f_0;
      item_b = (((void *)( item_b))) + 16;
      item->f_4 = slot;
      item->f_8 = slot_b;
      item->f_c = slot_c;
      item = (((void *)( item))) + 16;
    }
    while (item_b != ((((void *)( ctx_b))) + 0x109));
  }
  else
  {
    do
    {
      slot = item_b->f_4;
      slot_b = item_b->f_8;
      slot_c = item_b->f_c;
      item->f_0 = item_b->f_0;
      item_b = (((void *)( item_b))) + 16;
      item->f_4 = slot;
      item->f_8 = slot_b;
      item->f_c = slot_c;
      item = (((void *)( item))) + 16;
    }
    while (item_b != ((((void *)( ctx_b))) + 0x109));
  }
  item_b = (((void *)( ctx_b))) + 0x109;
  item = (((void *)( ctx))) + 0x14c;
  if (((gt_ptr_misalign(item_b, 4) | gt_ptr_misalign(item, 4))) == 0)
  {
    do
    {
      slot = item_b->f_4;
      slot_b = item_b->f_8;
      slot_c = item_b->f_c;
      item->f_0 = item_b->f_0;
      item_b = (((void *)( item_b))) + 0x10;
      item->f_4 = slot;
      item->f_8 = slot_b;
      item->f_c = slot_c;
      item = (((void *)( item))) + 0x10;
    }
    while ((((void *)( item_b))) != (((void *)( ctx_b))) + 0x1c9);
  }
  else
  {
    do
    {
      slot = item_b->f_4;
      slot_b = item_b->f_8;
      slot_c = item_b->f_c;
      item->f_0 = item_b->f_0;
      item_b = (((void *)( item_b))) + 0x10;
      item->f_4 = slot;
      item->f_8 = slot_b;
      item->f_c = slot_c;
      item = (((void *)( item))) + 0x10;
    }
    while ((((void *)( item_b))) != (((void *)( ctx_b))) + 0x1c9);
  }
  slot_b = ctx_b->f_1cd;
  slot = ctx_b->f_1d1;
  ctx->f_20c = ctx_b->f_1c9;
  ctx->f_214 = slot;
  ctx->f_210 = slot_b;
  ctx->f_218 = ctx_b->f_1d5;
  slot = ctx_b->f_1dd;
  slot_b = ctx_b->f_1e1;
  ctx->f_220 = ctx_b->f_1d9;
  ctx->f_224 = slot;
  ctx->f_228 = slot_b;
  slot_b = ctx_b->f_1e9;
  slot = ctx_b->f_1f1;
  slot_c = ctx_b->f_1ed;
  ctx->f_304 = ctx_b->f_1e5;
  ctx->f_310 = slot;
  ctx->f_308 = slot_b;
  ctx->f_30c = slot_c;
  return ((void *)( (((GenObj_t17_arg1_757d41 *) ((void *) ctx_b + 0x1f5)))));
}
