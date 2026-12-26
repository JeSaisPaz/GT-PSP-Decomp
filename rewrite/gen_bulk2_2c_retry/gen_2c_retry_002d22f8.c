/* GT PSP EBOOT 0x002d22f8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_002d22f8(GenObj_2c_retry_arg0_2b2312 *value, GenObj_2c_retry_arg1_31e67e *object2)
{
  u32 word;
  word = 0;
  if ((value->f_28 != 0) && ((word = 1, (value->f_2c != object2->f_0) || (((u32) value->f_24) != ((object2->f_4 & 0x1ffffU) >> 1)))))
  {
    word = 0;
  }
  return word;
}
