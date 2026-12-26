/* GT PSP EBOOT 0x0035d010 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_0035d010(GenObj_33_retry_arg0_9d3597 *value, u8 *object2, u32 value3, void *value4, void *value5)
{
  u32 result;
  s32 state;
  u32 result2;
  result = gen_callee_134c17_00375794(0, 0);
  result2 = gen_callee_8615a0_00377bf4(result);
  gen_callee_72c0ad_00375794(0, value->f_10);
  state = gen_callee_e3f0b9_00377c8c(object2, value3, value4, value5);
  gen_callee_72c0ad_00375794(0, result2);
  gen_callee_e6329f_00331254(result2);
  if (state == 0)
  {
    *object2 = 0;
  }
  return;
}
