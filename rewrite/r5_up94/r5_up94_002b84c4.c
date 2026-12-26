/* GT PSP EBOOT 0x002b84c4 - leaf helper */
#include "r5_up94.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up94_002b84c4(void *source, u32 input, float f1, float f2, float f3)
{
  GenFrame_002b84c4 frame;
  u32 ok;
  void *data_ptr;
  ok = callee_002b8430(source, &frame.f_30, frame.f_2c);
  if ((ok != 0) && ((data_ptr = gen_callee_3c6876_fixeed914_002b7e00(GT_LOAD_P(void, frame.f_30_ptr), frame.f_2c[0]), data_ptr != 0)))
  {
    callee_002b7f54(data_ptr, f1, 1.0f);
    callee_002b7f80(data_ptr, f2);
    callee_002b7fac(data_ptr, f3);
    callee_002b7fd8(data_ptr, input);
    callee_002b8008(data_ptr);
    callee_002b817c(data_ptr);
  }
  return;
}
