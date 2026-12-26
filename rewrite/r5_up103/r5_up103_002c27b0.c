/* GT PSP EBOOT 0x002c27b0 - leaf helper */
#include "r5_up103.h"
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

u32 r5_up103_002c27b0(GenObj_up103_arg0_d1124c *source)
{
  GenFrame_002c27b0 frame;
  u32 outcome;
  u32 computed;
  u32 call_outcome;
  callee_003304e0(((void *) source) + 8);
  source->f_25b2 = 1;
  frame.f_1c = 0x2000;
  GT_STORE_P(frame.f_18 , gen_code_002c2414);
  frame.f_20 = 0;
  GT_STORE_P(frame.f_14 , source);
  outcome = callee_0032a314(1, 0);
  computed = callee_0032a134(outcome);
  call_outcome = callee_0031792c(&frame.f_18, &frame.f_20, computed, 0);
  source->f_25b8 = call_outcome;
  return callee_bdf83c_0033057c(((void *) source) + 8);
}
