/* GT PSP EBOOT 0x002d210c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_002d210c(GenObj_2c_retry_arg0_b5a624 *value, GenObj_2c_retry_arg1_31e67e *object2)
{
  u32 word;
  word = 0;
  if ((value->f_24 != 0) && ((word = 1, (value->f_28 != object2->f_0) || (value->f_2c != object2->f_4))))
  {
    word = 0;
  }
  return word;
}
