/* GT PSP EBOOT 0x002ba090 - leaf helper */
#include "r5_up97.h"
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

void fn_str_d_02d_03d_002ba090(u32 source, u32 input, u32 target)
{
  u32 outcome;
  u32 computed;
  u32 call_outcome;
  u32 status;
  u32 lookup_outcome;
  if (source == 0x481907ff)
  {
    callee_6ee0a8_00378830(input, gen_str_004b0638, target);
    return;
  }
  outcome = (source / 1000) / 0x3c;
  status = outcome / 0x3c;
  call_outcome = GenSrem(source, 1000);
  computed = GenSrem(source / 1000, 0x3c);
  lookup_outcome = GenSrem(outcome, 0x3c);
  if (status == 0)
  {
    callee_94a38b_0033367c(gt_ptr_from_u32(input), target, gen_str_004b0658, lookup_outcome, computed, call_outcome, call_outcome, lookup_outcome);
    return;
  }
  callee_94a38b_0033367c(gt_ptr_from_u32(input), target, gen_str_004b0644, status, lookup_outcome, computed, call_outcome, lookup_outcome);
  return;
}
