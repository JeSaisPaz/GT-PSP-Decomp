/* GT PSP EBOOT 0x000d04bc - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d04bc_op(u32 *ctx, u32 *ctx_b)
{
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  GenObj_t11_000d04bc_ptr *item;
  u32 *ref;
  GenObj_t11_000d04bc_ptr3 *item_b;
  ref = ctx_b;
  do
  {
    item_b = ((void *)( ctx));
    item = ((void *)( ref));
    slot = item->f_4;
    slot_b = item->f_8;
    slot_c = item->f_c;
    item_b->f_0 = item->f_0;
    ref = (((void *)( item))) + 0x10;
    item_b->f_4 = slot;
    item_b->f_8 = slot_b;
    item_b->f_c = slot_c;
    ctx = &item_b->f_10;
  }
  while (ref != ((((void *)( ctx_b))) + 128));
  slot = *ref;
  item_b->f_14 = item->f_14;
  item_b->f_10 = slot;
  return;
}
