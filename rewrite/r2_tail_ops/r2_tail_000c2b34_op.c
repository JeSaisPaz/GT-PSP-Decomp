/* GT PSP EBOOT 0x000c2b34 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r2_tail_000c2b34_op(float fvalue, s32 *ctx_b, s32 arg_c, GenObj_tailfin_arg3_ddcd27 *ctx_d, s32 *ctx_e)
{
  s32 ref;
  u32 index;
  GenObj_tailfin_000c2b34_tmp *item;
  u32 slot;
  u32 status;
  s32 index_b;
  u32 index_c;
  s32 ref_b;
  GenObj_tailfin_000c2b34_tmp *outcome;
  s32 cursor;
  index_b = *ctx_b;
  outcome = (GenObj_tailfin_000c2b34_tmp *) r2_fn_b_000c10c4(ctx_b, 0);
  if (fvalue < outcome->f_14)
  {
    slot = 1;
    *ctx_e = index_b - 1;
    ctx_d->f_0_s32 = 0;
  }
  else
  {
    outcome = (GenObj_tailfin_000c2b34_tmp *) r2_fn_b_000c10c4(ctx_b, index_b - 1);
    slot = 2;
    if (outcome->f_14 <= fvalue)
    {
      *ctx_e = index_b - 1;
      ctx_d->f_0_s32 = 0;
    }
    else
    {
      index_c = 0;
      if (index_b < 0)
      {
        slot = 0;
      }
      else
      {
        status = 0;
        while (1)
        {
          index = -index_c;
          if (status != 0)
          {
            index = index_c;
          }
          arg_c = arg_c + (s32) index;
          index_c = index_c + 1;
          ref = arg_c + index_b;
          if ((-1 < arg_c) && ((ref = arg_c, index_b <= arg_c)))
          {
            ref = arg_c - index_b;
          }
          cursor = ref - 1;
          if (ref != 0)
          {
            ref_b = cursor;
            if (cursor < 0)
            {
              ref_b = cursor + index_b;
            }
            item = (GenObj_tailfin_000c2b34_tmp *) r2_fn_b_000c10c4(ctx_b, ref_b);
            if ((item->f_14 <= fvalue) && ((item = (GenObj_tailfin_000c2b34_tmp *) r2_fn_b_000c10c4(ctx_b, ref), fvalue < item->f_14)))
            {
              *ctx_e = ref_b;
              ctx_d->f_0_s32 = ref;
              return 3;
            }
          }
          if (index_b < (s32) index_c)
            break;
          status = index_c & 1;
        }
        slot = 0;
      }
    }
  }
  return slot;
}
