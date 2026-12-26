/* GT PSP EBOOT 0x002c8cb4 - leaf helper */
#include "r5_up110.h"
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

void r5_up110_002c8cb4(GenObj_up110_arg0_d1e572 *source)
{
  GenFrame_002c8cb4 frame;
  u32 outcome;
  u32 computed;
  u32 call_outcome;
  source->f_305 = 1;
  source->f_306 = 0;
  source->f_304 = 0;
  frame.f_1c = 0x800;
  GT_STORE_P(frame.f_18 , gen_code_002ca964);
  frame.f_20 = 0;
  GT_STORE_P(frame.f_14 , source);
  outcome = callee_0032a314(3, 0);
  computed = callee_0032a134(outcome);
  call_outcome = callee_0031792c(&frame.f_18, &frame.f_20, computed, 0);
  source->f_300 = call_outcome;
  return;
}
