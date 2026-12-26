/* GT PSP EBOOT 0x002caa1c - leaf helper */
#include "r5_up111.h"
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

void r5_up111_002caa1c(u32 source, GenObj_up111_arg1_91a27a *input)
{
  GenFrame_002caa1c frame;
  u32 outcome;
  u32 computed;
  u32 call_outcome;
  (void) source;
  input->f_d4 = 1;
  frame.f_1c = 0x2800;
  GT_STORE_P(frame.f_18 , gen_code_002c9bf4);
  frame.f_20 = 0;
  GT_STORE_P(frame.f_14 , input);
  outcome = callee_0032a314(3, 0);
  computed = callee_0032a134(outcome);
  call_outcome = callee_7fc1d4_0031792c(&frame.f_18, &frame.f_20, computed, 0);
  input->f_d0 = call_outcome;
  return;
}
