/* GT PSP EBOOT 0x002ba178 - leaf helper */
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

void fn_str_fn_02d_03d_002ba178(s32 source, u32 input, u32 target)
{
  s32 status;
  s32 outcome;
  s32 computed;
  s32 lock_status;
  if (source == 0x481907ff)
  {
    callee_6ee0a8_00378830(input, gen_str_004b0668, target);
    return;
  }
  computed = (source / 1000) / 0x3c;
  status = computed / 0x3c;
  outcome = GenSrem(source / 1000, 0x3c);
  lock_status = GenSrem(computed, 0x3c);
  source = GenSrem(source, 1000);
  if (lock_status < 1)
  {
    callee_f2c73f_0033367c(gt_ptr_from_u32(input), target, gen_str_004b0670, outcome, source);
    return;
  }
  if (status < 1)
  {
    callee_94a38b_0033367c(gt_ptr_from_u32(input), target, gen_str_004b0658, lock_status, outcome, source, source);
    return;
  }
  callee_94a38b_0033367c(gt_ptr_from_u32(input), target, gen_str_004b0644, status, lock_status, outcome, source);
  return;
}
