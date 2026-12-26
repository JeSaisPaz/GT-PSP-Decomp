/* GT PSP EBOOT 0x002d2144 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d2144(float fvalue, GenObj_2c_retry_arg1_362942 *value2, s32 value3)
{
  u16 word;
  if (value3 == 0)
  {
    word = (u16) ((s32) fvalue);
    if (2.1474836e+09f <= fvalue)
    {
      word = (u16) ((s32) GenSubF(fvalue, 2.1474836e+09f));
    }
    value2->f_34 = word;
  }
  return;
}
