/* GT PSP EBOOT 0x000c10d4 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000c10d4_op(float fvalue, float fvalue2, GenObj_t16_arg2_0fe2ac *ctx_c, s32 arg_d)
{
  GenObj_t16_000c10d4_tmp3 *item;
  GenObj_t16_000c10d4_tmp3 *item_b;
  s32 count;
  s32 i;
  fvalue2 = GenMulF(fvalue2, 0.5f);
  count = ctx_c->f_0_s32;
  if (arg_d < 1)
  {
    if (arg_d == 0)
    {
      if (fvalue < fvalue2)
      {
        item = r2_fn_b_000c10c4(ctx_c, arg_d);
        if (item->f_14 <= fvalue)
        {
          return 1;
        }
        return 0;
      }
      if (fvalue <= fvalue2)
      {
        return 0;
      }
      item = r2_fn_b_000c10c4(ctx_c, count - 1);
      if (fvalue < item->f_14)
      {
        return count - 1;
      }
      return 0;
    }
    if (count < 1)
    {
      return 0;
    }
    i = 0;
    do
    {
      item_b = r2_fn_b_000c10c4(ctx_c, i);
      if (fvalue < item_b->f_14)
      {
        return i;
      }
      i = i + 1;
    }
    while (count != i);
    return 0;
  }
  if (arg_d < (count - 1))
  {
    item = r2_fn_b_000c10c4(ctx_c, arg_d);
    if (item->f_14 <= fvalue)
    {
      return arg_d + 1;
    }
    item = r2_fn_b_000c10c4(ctx_c, arg_d - 1);
    if (fvalue < item->f_14)
    {
      return arg_d - 1;
    }
    return arg_d;
  }
  item = r2_fn_b_000c10c4(ctx_c, count - 1);
  if (fvalue < item->f_14)
  {
    if (fvalue2 <= fvalue)
    {
      item = r2_fn_b_000c10c4(ctx_c, count - 2);
      if (item->f_14 <= fvalue)
      {
        return arg_d;
      }
      return arg_d - 1;
    }
  }
  return 0;
}
