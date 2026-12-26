/* GT PSP EBOOT 0x000a66f4 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000a66f4_op(s32 *ctx)
{
  u8 slot;
  GenObj_t02_000a66f4_ptr *item;
  s32 status;
  GenObj_t02_000a66f4_tmp2 *item_b;
  item = r2_fn_0015e4ec((*ctx) + 0x10);
  item_b = GT_LOAD_P(GenObj_t02_000a66f4_tmp2, item->f_0);
  slot = 1;
  if (item_b != 0)
  {
    status = r2_fn_003291a8((((void *)( item_b))) + 8);
    slot = status == item_b->f_68;
  }
  return (u8) (slot ^ 1);
}
