/* GT PSP EBOOT 0x000a348c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a348c_op(GenObj_tail_arg0_4b6f10 *ctx, u32 *ctx_b)
{
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  u32 slot_d;
  GenObj_tail_000a348c_tmp5 *item;
  GenObj_tail_000a348c_ptr2 *item_b;
  GenObj_tail_000a348c_ptr2 *item_c;
  u32 *ref;
  item = GT_LOAD_P(GenObj_tail_000a348c_tmp5, ctx->f_0);
  item_b = (((void *)( ctx_b))) + 4;
  slot_b = item->f_4;
  item = (((void *)( ((((void *)( item))) + (item->f_8 * 0x180))))) + 0x30;
  item_c = ((void *)( (&item->f_8)));
  *ctx_b = (((slot_b << 0x18) | (((slot_b >> 8) & 0xff) << 0x10)) | (((slot_b >> 0x10) & 0xff) << 8)) | (slot_b >> 0x18);
  ref = ((void *)( ((((void *)( item))) + 0x188)));
  if (((gt_ptr_misalign(item_c, 4) | gt_ptr_misalign(item_b, 4))) == 0)
  {
    do
    {
      slot_b = item_c->f_4;
      slot = item_c->f_8;
      slot_c = item_c->f_c;
      item_b->f_0 = item_c->f_0;
      item_c = (((void *)( item_c))) + 0x10;
      item_b->f_4 = slot_b;
      item_b->f_8 = slot;
      item_b->f_c = slot_c;
      item_b = (((void *)( item_b))) + 0x10;
    }
    while ((((void *)( item_c))) != ref);
    return;
  }
  do
  {
    slot_b = item_c->f_0;
    slot = item_c->f_4;
    slot_c = item_c->f_8;
    slot_d = item_c->f_c;
    item_c = (((void *)( item_c))) + 0x10;
    item_b->f_0 = slot_b;
    item_b->f_4 = slot;
    item_b->f_8 = slot_c;
    item_b->f_c = slot_d;
    item_b = (((void *)( item_b))) + 16;
  }
  while ((((void *)( item_c))) != ref);
  return;
}
