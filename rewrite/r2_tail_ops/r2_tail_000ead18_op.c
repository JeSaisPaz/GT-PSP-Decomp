/* GT PSP EBOOT 0x000ead18 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ead18_op(GenObj_t14_arg0_d57e98 *ctx)
{
  s32 slot;
  GenObj_t14_000ead18_ptr *item;
  s32 slot_b;
  s32 slot_c;
  GenObj_t14_000ead18_ptr *item_b;
  s32 slot_d;
  s32 *ref;
  if (ctx->f_0 != 0)
  {
    item = (((void *)( ctx))) + 8;
    item_b = (((void *)( ctx))) + 0x48;
    if ((((s8)( ctx->f_88))) == '\0')
    {
      item = (((void *)( ctx))) + 0x48;
      item_b = (((void *)( ctx))) + 8;
    }
    ref = (((void *)( item))) + 0x40;
    if (((gt_ptr_misalign(item, 4) | gt_ptr_misalign(item_b, 4))) == 0)
    {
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
        item_b = (((void *)( item_b))) + 16;
      }
      while ((((void *)( item))) != ref);
      return;
    }
    do
    {
      slot = item->f_0;
      slot_b = item->f_4;
      slot_c = item->f_8;
      slot_d = item->f_c;
      item = (((void *)( item))) + 16;
      item_b->f_0 = slot;
      item_b->f_4 = slot_b;
      item_b->f_8 = slot_c;
      item_b->f_c = slot_d;
      item_b = (((void *)( item_b))) + 16;
    }
    while ((((void *)( item))) != ref);
  }
  return;
}
