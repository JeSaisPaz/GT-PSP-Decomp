/* GT PSP EBOOT 0x0012d350 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r2_sample_0012d350(u32 value1, u32 value2)
{
  GenFrame_0012d350 frame;
  u32 result;
  u32 result2;
  GenObj_r2_sample_0012d350_tmp3 *entry;
  result = gen_callee_001323fc();
  result = gen_callee_00132578(result, ((u64) (u32) (value2) << 32) | (u32) (value1));
  result2 = gen_callee_001323fc();
  entry = gen_callee_00132544(result2, result, 0x22, frame.f_30);
  result = 0;
  if (entry != 0)
  {
    entry = gen_callee2_001323fc();
    result = gen_callee_00133d90(entry->f_1ec, frame.f_2c);
  }
  return result;
}
