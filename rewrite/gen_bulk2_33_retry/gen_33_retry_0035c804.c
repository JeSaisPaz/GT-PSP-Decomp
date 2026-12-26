/* GT PSP EBOOT 0x0035c804 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_33_retry_0035c804(s32 *object, s32 value2)
{
  u32 result;
  s32 word;
  result = gen_callee_e87c0d_00476888();
  word = *object;
  *object = (*object) + value2;
  gen_callee_718ede_004768a8(result);
  return word;
}
