/* GT PSP EBOOT 0x000e1dc4 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000e1dc4_op(GenObj_t12_arg0_956c27 *ctx)
{
  s32 status;
  u32 slot;
  GenObj_t12_000e1dc4_tmp3 *item;
  item = GT_LOAD_P(GenObj_t12_000e1dc4_tmp3, ctx->f_0);
  status = r2_fn_000e111c(ctx);
  if (status == 0)
  {
    if (item->f_4c8 == 4)
    {
      item->f_4c8_u32 = 0;
      slot = item->f_4cc;
    }
    else
    {
      slot = 0;
    }
  }
  else
  {
    status = item->f_4c8;
    if (status == 0)
    {
      item->f_4c8 = 1;
    }
    slot = 0;
    if (status == 0)
    {
      if (item->f_4c8 == 1)
      {
        item->f_4c8 = 0;
        slot = 0;
      }
      else
      {
        slot = 0;
      }
    }
  }
  return slot;
}
