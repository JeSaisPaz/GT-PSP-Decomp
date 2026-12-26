/* GT PSP EBOOT 0x002d2068 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d2068(GenObj_2c_retry_arg0_9339f1 *value)
{
  value->f_1d = 0;
  value->f_20 = 0;
  gen_callee_3ef559_002b7ef8(GT_LOAD_P(s32, value->f_28), 0);
  return;
}
