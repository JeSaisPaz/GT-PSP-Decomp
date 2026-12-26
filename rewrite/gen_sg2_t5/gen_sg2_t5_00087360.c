/* GT PSP EBOOT 0x00087360 - leaf helper */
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

void gen_sg2_t5_00087360(GenObj_sg2_t5_arg0_354542 *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_00087360 frame;
  frame.f_c0[0] = 0x1f;
  frame.f_b8 = value2;
  frame.f_b4 = value3;
  frame.f_b0 = value4 & 0xff;
  gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_c0);
  if (GT_LOAD_FN(GenVfn_00087360_1, value->f_28) != 0)
  {
    GT_LOAD_FN(GenVfn_00087360_1, value->f_28)(value2, value3, value4 & 0xff, value->f_30);
  }
  return;
}
