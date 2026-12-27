/* GT PSP EBOOT 0x00283b50 - leaf helper */
#include "r5_up32.h"
#include "../include/gt_script.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up32_00283b50(void *value, GenObj_up32_arg1_8ca78a *value2, u32 value3, u32 value4)
{
  GenFrame_00283b50 frame;
  u64 result;
  (void) value3;
  if (!gt_script_number((char *) frame.f_3f, 0x20, value2->f_14, 1))
  {
    result = gen_callee_f6c8b6_0036cf28(value2->f_14);
    gen_callee_bbf1d1_0033367c(frame.f_3f, 0x20, gen_arru8_004ad9bc, value4, (s32) result, (s32) (((u64) result) >> 0x20));
  }
  gen_callee_b22c20_00381eb8(value, frame.f_3f, &frame.f_40);
  return value;
}
