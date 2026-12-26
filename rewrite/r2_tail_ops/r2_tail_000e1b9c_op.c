/* GT PSP EBOOT 0x000e1b9c - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000e1b9c_op(GenObj_t11_arg0_dfb6d6 *ctx)
{
  u8 slot;
  GenObj_t11_000e1b9c_tmp *item;
  item = GT_LOAD_P(GenObj_t11_000e1b9c_tmp, ctx->f_0);
  if (item->f_534 == 1)
  {
    slot = 1;
  }
  else
  {
    slot = 0;
    if (item->f_548 != (-1))
    {
      if (item->f_548 == item->f_54c)
      {
        if (1 < item->f_550)
        {
          item = r2_fn_00304a58(GT_LOAD_P(GenObj_t11_000e1b9c_tmp, item->f_a8));
          if (item == 0)
          {
            slot = GT_LOAD_P(GenObj_t11_000e1b9c_tmp, ctx->f_0)->f_524_u8;
          }
          else
          {
            slot = 1;
          }
        }
      }
      else
      {
        slot = 1;
      }
    }
  }
  return (u8) (slot);
}
