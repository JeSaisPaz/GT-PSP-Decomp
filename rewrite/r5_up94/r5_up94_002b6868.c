/* GT PSP EBOOT 0x002b6868 - leaf helper */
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

void *r5_up94_002b6868(GenObj_up94_arg0_9a4c87 *source)
{
  GenFrame_002b6868 frame;
  s32 outcome;
  u32 computed;
  u32 call_outcome;
  u32 lookup_outcome;
  u32 final_outcome;
  outcome = callee_004161b8(gen_arru8_004fba70);
  computed = callee_003274d8(0x80, outcome << 7);
  callee_00327760(gen_arrs32_004fba54, computed, outcome << 7, 0x80);
  callee_002cfe70();
  source->f_4c = 1;
  GT_STORE_P(frame.f_20 , gen_code_002b6d68);
  GT_STORE_P(frame.f_1c , source);
  call_outcome = callee_0032a314(6, 0xffffffc0);
  lookup_outcome = callee_0032a134(call_outcome);
  final_outcome = callee_0031796c(&frame.f_20, lookup_outcome, 0);
  source->f_40 = final_outcome;
  return gt_ptr_from_u32(final_outcome);
}
