/* GT PSP EBOOT 0x002d2080 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d2080(GenObj_2c_retry_arg0_25bd45 *value)
{
  if (((u8) value->f_21) != '\0')
  {
    value->f_20 = 1;
  }
  gen_callee_3ef559_002b7ef8(GT_LOAD_P(s32, value->f_28), 1);
  return;
}
