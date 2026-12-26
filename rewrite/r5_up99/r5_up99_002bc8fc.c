/* GT PSP EBOOT 0x002bc8fc - leaf helper */
#include "r5_up99.h"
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

void r5_up99_002bc8fc(u32 value, GenObj_up99_arg1_cd63f9 *object2)
{
  GenFrame_002bc8fc frame;
  frame.f_24 = object2->f_4;
  frame.f_28 = object2->f_0;
  frame.f_30 = 0;
  frame.f_2c = 0;
  frame.f_20 = 0;
  frame.f_1c = 0;
  gen_callee_e58c71_002bc880(value, &frame.f_30, &frame.f_28);
  return;
}
