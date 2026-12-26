/* GT PSP EBOOT 0x000dca58 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000dca58_op(GenObj_t14_arg0_3a417b *arg)
{
  GenObj_t14_000dca58_tmp *item;
  s32 status;
  GenObj_t14_000dca58_tmp3 *item_b;
  s32 index;
  s32 index_b;
  s32 index_c;
  s32 index_d;
  s32 limit;
  if ((((arg->f_5d0 != 0) && (arg->f_5d4 != 0)) && ((item = r2_fn_000fa398(GT_LOAD_P(void, arg->f_14_ptr)), item != 0))) && (0 < item->f_10))
  {
    index_d = 0;
    item_b = GT_LOAD_P(GenObj_t14_000dca58_tmp3, item->f_14);
    while (1)
    {
      item_b = (((void *)( item_b))) + (index_d * 0x20);
      status = r2_fn_a_000fa620(GT_LOAD_P(void, arg->f_14_ptr), item_b->f_4);
      if (status < 0)
      {
        limit = item->f_10;
      }
      else
        if (item_b->f_8 < 1)
      {
        limit = item->f_10;
      }
      else
      {
        index_c = 0;
        index_b = 0;
        do
        {
          index = index_b + item_b->f_c;
          r2_fn_000dc984(arg, status, index, index + 0x10, 0, 0);
          index_c = index_c + 1;
          index_b = index_b + 0x30;
        }
        while (index_c < item_b->f_8);
        limit = item->f_10;
      }
      index_d = index_d + 1;
      if (((s32) (__INTPTR_TYPE__) limit) <= ((s32) (__INTPTR_TYPE__) index_d))
        break;
      item_b = GT_LOAD_P(GenObj_t14_000dca58_tmp3, item->f_14);
    }

  }
  return;
}
