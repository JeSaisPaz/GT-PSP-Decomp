/* GT PSP EBOOT 0x002ba778 - leaf helper */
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

void fn_str_fn_02d_02d_04d_02d_02d_002ba778(s32 source, s32 input, u32 target, u32 payload)
{
  GenFrame_002ba778 frame;
  s32 status;
  s8 *data_ptr;
  u32 outcome;
  u32 computed;
  u64 call_outcome;
  if ((source == 0) && (input == 0))
  {
    callee_6ee0a8_00378830(target, gen_arrs8_0048c6bc, payload);
    return;
  }
  call_outcome = callee_00317740(source, input, payload);
  frame.f_3b = (u8) ((call_outcome) >> 0x28);
  computed = ((u32) call_outcome) >> 0x18;
  frame.f_3e = (u8) ((call_outcome) >> 0x10);
  frame.f_40 = (s16) call_outcome;
  status = callee_00345688(gen_data_00565524);
  data_ptr = (void *) gen_str_004b068c;
  outcome = (s32) frame.f_40;
  if (status != 0)
  {
    data_ptr = (void *) gen_str_004b06a8;
    outcome = computed;
    computed = (s32) frame.f_40;
  }
  callee_f0d8bd_0033367c(gt_ptr_from_u32(target), payload, data_ptr, outcome, frame.f_3e, computed, ((u32) ((call_outcome) >> 0x20)) & 0xff, frame.f_3b);
  return;
}
