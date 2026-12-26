/* GT PSP EBOOT 0x000c2cb8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000c2cb8_op(float fvalue, s32 *object2, s32 value3, GenObj_rem_arg3_86980b *object4, s32 *object5)
{
  s32 hi_idx;
  u32 offset;
  GenObj_rem_000c2cb8_tmp *entry;
  u32 result;
  u32 state;
  s32 offset2;
  s32 lo_idx;
  u32 offset3;
  float fvalue2;
  s32 prev_idx;
  GenObj_rem_000c2cb8_tmp *result2;
  offset2 = *object2;
  if (1 < offset2)
  {
    lo_idx = offset2 - 2;
    result2 = (GenObj_rem_000c2cb8_tmp *) gen_callee_81e002_000c10c4(object2, offset2 - 1);
    fvalue2 = result2->f_14;
    result2 = (GenObj_rem_000c2cb8_tmp *) gen_callee_81e002_000c10c4(object2, lo_idx);
    if (fvalue2 < result2->f_14)
    {
      result2 = (GenObj_rem_000c2cb8_tmp *) gen_callee_81e002_000c10c4(object2, 0);
      result = 1;
      if (result2->f_14 <= fvalue)
      {
        result2 = (GenObj_rem_000c2cb8_tmp *) gen_callee_81e002_000c10c4(object2, lo_idx);
        result = 2;
        if (result2->f_14 <= fvalue)
        {
          *object5 = lo_idx;
          object4->f_0_s32 = 0;
        }
        else
        {
          offset3 = 0;
          state = 0;
          do
          {
            offset = -offset3;
            if (state != 0)
            {
              offset = offset3;
            }
            value3 = value3 + (s32) offset;
            offset3 = offset3 + 1;
            hi_idx = value3 + offset2;
            if (((-1) < value3) && ((hi_idx = value3, offset2 <= value3)))
            {
              hi_idx = value3 - offset2;
            }
            prev_idx = hi_idx - 1;
            if (hi_idx != 0)
            {
              lo_idx = prev_idx;
              if (prev_idx < 0)
              {
                lo_idx = prev_idx + offset2;
              }
              entry = (GenObj_rem_000c2cb8_tmp *) gen_callee_81e002_000c10c4(object2, lo_idx);
              if ((entry->f_14 <= fvalue) && ((entry = (GenObj_rem_000c2cb8_tmp *) gen_callee_81e002_000c10c4(object2, hi_idx), fvalue < entry->f_14)))
              {
                *object5 = lo_idx;
                object4->f_0_s32 = hi_idx;
                return 3;
              }
            }
            state = offset3 & 1;
          }
          while (((s32) offset3) <= offset2);
          result = 0;
        }
      }
      else
      {
        *object5 = offset2 + (-1);
        object4->f_0_s32 = 0;
      }
      return result;
    }
  }
  result = gen_callee_965ea0_000c2b34(fvalue, object2, value3, object4, object5);
  return result;
}
