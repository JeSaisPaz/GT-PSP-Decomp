/* GT PSP EBOOT 0x000873e0 - leaf helper */
#include "gen_sg2_t5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void gen_sg2_t5_000873e0(GenObj_sg2_t5_arg0_af1c16 *value)
{
  s32 state;
  GenObj_sg2_t5_000873e0_ptr *entry;
  u32 result;
  s32 offset;
  if (GT_LOAD_FN(GenVfn_000873e0_1, value->f_20) != 0)
  {
    GT_LOAD_FN(GenVfn_000873e0_1, value->f_20)(value->f_30);
  }
  state = gen_callee_680d0f_000d5f80(value->f_4);
  if (0 < state)
  {
    result = value->f_4;
    offset = 0;
    while (1)
    {
      entry = gen_callee_d68435_000d6588(result, offset);
      if (entry != 0)
      {
        GT_LOAD_FN(GenVfn_000873e0_2, GT_LOAD_P(GenVt_000873e0_ptr, entry->f_0)->f_10)(entry, 1);
        GT_LOAD_FN(GenVfn_000873e0_2, GT_LOAD_P(GenVt_000873e0_ptr, entry->f_0)->f_1c)(entry, 0);
      }
      if (state == (offset + 1))
        break;
      result = value->f_4;
      offset = offset + 1;
    }

  }
  return;
}
