/* GT PSP EBOOT 0x00277e18 - leaf helper */
#include "r5_up48.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up48_00277e18(GenObj_up48_arg0_fe7b6b *value, s32 value2)
{
  gen_callee_a875ed_003304e0(gen_arru8_004fb450);
  if (value2 != 0)
  {
    gen_callee_7ab760_00257a08(value2);
  }
  if (value->f_1c != 0)
  {
    gen_callee_d11711_00257930(GT_LOAD_P(void, value->f_1c_ptr));
  }
  value->f_1c = value2;
  return gen_callee_bdf83c_0033057c(gen_arru8_004fb450);
}
