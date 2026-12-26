/* GT PSP EBOOT 0x0012e908 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r2_sample_0012e908(GenObj_r2_sample_arg0_90e8b7 *value, u32 value2)
{
  (void) value2;
  GenFrame_0012e908 frame;
  u32 result;
  result = gen_callee_001323fc();
  gen_callee_00132584(result, ((u64) (u32) (value->f_2c) << 32) | (u32) (value->f_28), frame.f_30);
  return (u8) (frame.f_19);
}
