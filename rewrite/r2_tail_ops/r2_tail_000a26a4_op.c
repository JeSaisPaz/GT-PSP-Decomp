/* GT PSP EBOOT 0x000a26a4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a26a4_op(GenObj_tail_arg0_dfe249 *ctx, u32 arg_b, u32 arg_c, u32 arg_d, s32 arg_e, s32 arg_f)
{
  s32 index;
  s32 status_b;
  s32 status_c;
  s32 status_d;
  s32 count;
  s32 i;
  u64 outcome;
  u64 other;
  u32 slot;
  u8 *base;
  u8 *cursor;
  (void) arg_b;
  index = r2_fn_0012c69c(arg_c, arg_d);
  base = (u8 *) GT_LOAD_P(GenObj_tail_GenObjNest_000a26a4_1, ctx->f_0) + 0x38;
  cursor = base;
  for (count = 0; count != 3; count++, cursor += 0x180)
  {
    status_b = r2_fn_0012ed40(cursor);
    status_c = r2_fn_0012eda0(cursor);
    status_d = arg_e;
    if (index == 2)
    {
      if ((status_b == arg_e) && (status_c == arg_e))
      {
        continue;
      }
    }
    else if (index == 3)
    {
      if ((status_b == arg_f) && (status_c == arg_f))
      {
        continue;
      }
    }
    else if (index != 0)
    {
      status_d = -1;
    }
    else
    {
      if ((status_b != arg_e) && (status_b != arg_f) && (status_c != arg_e) && (status_c != arg_f))
      {
        continue;
      }
      outcome = r2_fn_0012e558(r2_fn_000a2608(ctx));
      r2_fn_00130f78(outcome);
      outcome = r2_fn_0012f89c();
      other = r2_fn_0012f8b0();
      r2_fn_0012f88c();
      for (i = 0; i != 3; i++, base += 0x180)
      {
        r2_fn_001308d0(base, 0, (u32) outcome, (u32) (outcome >> 32));
        r2_fn_001308d0(base, 0, (u32) other, (u32) (other >> 32));
      }
      return;
    }
    if (status_d == -1)
    {
      continue;
    }
    r2_fn_000a1e54(ctx);
    for (slot = 0x19; slot != 0x1b; slot++)
    {
      outcome = r2_fn_0012b95c(GT_LOAD_P(GenObj_tail_GenObjNest_000a26a4_1, ctx->f_0)->f_4c0, slot, status_d);
      if (outcome != ~(u64) 0)
      {
        for (i = 0; i != 3; i++)
        {
          r2_fn_001308d0(base + (i * 0x180), 0, (u32) outcome, (u32) (outcome >> 32));
        }
      }
    }
    r2_fn_000a1cd0(ctx);
    return;
  }
}
