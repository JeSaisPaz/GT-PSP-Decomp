/* GT PSP EBOOT 0x000a3628 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000a3628_op(GenObj_tail_arg0_b48a97 *ctx, u32 *ctx_b)
{
  u32 slot;
  GenObj_tail_000a3628_ptr2 *item;
  u32 slot_b;
  u32 slot_c;
  u32 slot_d;
  GenObj_tail_000a3628_tmp5 *item_b;
  GenObj_tail_000a3628_ptr2 *item_c;
  item_b = GT_LOAD_P(GenObj_tail_000a3628_tmp5, ctx->f_0);
  slot_b = item_b->f_4;
  item_c = (((void *)( ctx_b))) + 4;
  item = (((void *)( ((((void *)( item_b))) + (item_b->f_8 * 0x180))))) + 0x38;
  slot = 0;
  if (((((slot_b << 0x18) | (((slot_b >> 8) & 0xff) << 0x10)) | (((slot_b >> 0x10) & 0xff) << 8)) | (slot_b >> 0x18)) == (*ctx_b))
  {
    if (((gt_ptr_misalign(item_c, 4) | gt_ptr_misalign(item, 4))) != 0)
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
      while (item_c != ((((void *)( ctx_b))) + 388));
      return 1;
    }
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
    while (item_c != ((((void *)( ctx_b))) + 388));
    slot = 1;
  }
  return slot;
}
