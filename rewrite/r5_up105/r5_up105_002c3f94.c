/* GT PSP EBOOT 0x002c3f94 - leaf helper */
#include "r5_up105.h"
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

u32 r5_up105_002c3f94(GenObj_up105_arg0_4eb80a *source)
{
  GenFrame_002c3f94 frame;
  u32 outcome;
  u32 computed;
  u32 call_outcome;
  callee_00330888(((void *) source) + 8);
  source->f_566 = 1;
  GT_STORE_P(frame.f_20 , gen_code_002c4484);
  GT_STORE_P(frame.f_1c , source);
  outcome = callee_0032a314(6, 1);
  computed = callee_0032a134(outcome);
  call_outcome = callee_002c39b0(&frame.f_20, computed);
  source->f_56c = call_outcome;
  return callee_fc257e_00330b24(((void *) source) + 8);
}
