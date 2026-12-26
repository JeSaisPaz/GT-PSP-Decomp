/* GT PSP EBOOT 0x00095094 - leaf helper */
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

u32 gen_sg2_t5_00095094(GenObj_sg2_t5_arg0_73f006 *value, u32 value2, void *value3)
{
  GenFrame_00095094 frame;
  GenObj_sg2_t5_00095094_ptr *entry;
  u32 result;
  entry = gen_callee_cc7602_000f4d58(gt_ptr_from_u32(value->f_c), value2);
  if (entry == 0)
  {
    result = 1;
    if (value->f_4 == 0)
    {
      gen_callee_8c76c5_00127440(frame.f_40, frame.f_40, value2);
      frame.f_40[0] = 0x10;
      frame.f_32 = 0x1000;
    }
    else
    {
      GT_LOAD_FN(GenVfn_00095094_1, value->f_4)(value2, frame.f_40, value->f_8);
    }
  }
  else
  {
    result = GT_LOAD_FN(GenVfn_00095094_2, GT_LOAD_P(GenVt_00095094_ptr, entry->f_0)->f_64)(entry, frame.f_40, value2);
  }
  gen_callee_221b7e_001275f4(frame.f_40, value3);
  return result;
}
