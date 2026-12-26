/* GT PSP EBOOT 0x000eac88 - adapted operation */
#include "r2_tail_ops.h"

u32 *r2_tail_000eac88_op(GenObj_t13_arg0_38acb9 *ctx, u32 *ctx_b, u32 arg_c_word)
{
  u8 arg_c = (u8) arg_c_word;
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  GenObj_t13_000eac88_ptr *item;
  GenObj_t13_000eac88_ptr *item_b;
  if (ctx_b != 0)
  {
    item = ((void *)( ctx_b));
    item_b = (((void *)( ctx))) + 0x48;
    do
    {
      slot = item->f_4;
      slot_b = item->f_8;
      slot_c = item->f_c;
      item_b->f_0 = item->f_0;
      item = (((void *)( item))) + 0x10;
      item_b->f_4 = slot;
      item_b->f_8 = slot_b;
      item_b->f_c = slot_c;
      item_b = (((void *)( item_b))) + 0x10;
    }
    while (item != ((((void *)( ctx_b))) + 64));
    item = ((void *)( ctx_b));
    item_b = (((void *)( ctx))) + 8;
    do
    {
      slot = item->f_4;
      slot_b = item->f_8;
      slot_c = item->f_c;
      item_b->f_0 = item->f_0;
      item = (((void *)( item))) + 0x10;
      item_b->f_4 = slot;
      item_b->f_8 = slot_b;
      item_b->f_c = slot_c;
      item_b = (((void *)( item_b))) + 0x10;
    }
    while (item != ((((void *)( ctx_b))) + 64));
  }
  GT_STORE_P(ctx->f_0 , ctx_b);
  ctx->f_88 = arg_c;
  return (((void *)( ctx))) + 72;
}
