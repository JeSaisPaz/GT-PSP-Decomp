/* GT PSP EBOOT 0x000eb344 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000eb344_op(GenObj_t14_arg0_d3fe8f *arg)
{
  GenObj_t14_000eb344_ptr *item;
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  GenObj_t14_000eb344_ptr *item_b;
  u32 *ref;
  r2_fn_a_003304e0((((void *)( arg))) + 4);
  item = ((void *)( GT_LOAD_P(void, arg->f_38_ptr)));
  if (item != 0)
  {
    if (arg->f_280 == '\0')
    {
      ref = (((void *)( item))) + 0x120;
      item_b = ((void *)( (&arg->f_40)));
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
      while ((((void *)( item))) != ref);
    }
    else
    {
      item_b = ((void *)( (&arg->f_160)));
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
      while (item_b != ((((void *)( arg))) + 0x280));
      arg->f_280 = 0;
    }
  }
  r2_fn_b_0033057c((((void *)( arg))) + 4);
  return;
}
