/* GT PSP EBOOT 0x002b8fb8 - leaf helper */
#include "r5_up95.h"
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

void *r5_up95_002b8fb8(GenObj_up95_arg0_541e04 *source)
{
  GenFrame_002b8fb8 frame;
  u32 outcome;
  u32 computed;
  u32 call_outcome;
  source->f_14 = 1;
  GT_STORE_P(frame.f_20 , gen_code_002b8fa8);
  GT_STORE_P(frame.f_1c , source);
  outcome = callee_0032a314(5, 0);
  computed = callee_0032a134(outcome);
  call_outcome = callee_0031792c(&frame.f_20, ((void *) source) + 8, computed, 0);
  source->f_4 = call_outcome;
  return gt_ptr_from_u32(call_outcome);
}
