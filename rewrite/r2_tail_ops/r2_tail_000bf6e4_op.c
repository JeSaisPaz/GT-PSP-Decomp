/* GT PSP EBOOT 0x000bf6e4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000bf6e4_op(GenObj_t13_arg0_ac44da *ctx)
{
  s8 index;
  s32 status;
  GenObj_t13_000bf6e4_tmp2 *item;
  s32 index_b;
  GenObj_t13_000bf6e4_tmp4 *item_b;
  s32 status_b;
  u32 outcome;
  outcome = ctx->f_0;
  item_b = GT_LOAD_P(GenObj_t13_000bf6e4_tmp4, ctx->f_24);
  status_b = ctx->f_10;
  status = r2_fn_000ad6d4(outcome);
  index = '\0';
  if (0 < status)
  {
    index_b = 0;
    index = '\0';
    do
    {
      index_b = index_b + 1;
      item = r2_fn_000ae9fc(outcome, status_b);
      if (item != 0)
      {
        status_b = ((s32)( GT_LOAD_P(GenObj_t13_GenObjNest_000bf6e4_1, item->f_28)->f_51));
        if (status_b == (-1))
          break;
        index = index + '\x01';
      }
    }
    while (status != index_b);
  }
  item_b->f_50 = index;
  if (item_b->f_a1 == (-1))
  {
    item_b->f_a2_u8 = 0;
  }
  else
    if (((u8) item_b->f_a2) != 0xff)
  {
    item_b->f_a2 = ((u8) item_b->f_a2) + '\x01';
  }
  return;
}
