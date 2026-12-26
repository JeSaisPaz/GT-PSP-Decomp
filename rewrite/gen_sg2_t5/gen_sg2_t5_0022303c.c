/* GT PSP EBOOT 0x0022303c - leaf helper */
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

u32 gen_sg2_t5_0022303c(GenObj_sg2_t5_arg0_154a6c *value)
{
  s32 state;
  state = 0;
  if (GT_LOAD_FN(GenVfn_0022303c_1, value->f_30) != 0)
  {
    state = GT_LOAD_FN(GenVfn_0022303c_1, value->f_30)(gt_u32_from_ptr(value));
  }
  gen_callee_a875ed_003304e0(value);
  value->f_2d = (s8) state;
  if (state != 0)
  {
    value->f_34 = 1000000;
  }
  value->f_2c = 1;
  return gen_callee_bdf83c_0033057c(value);
}
