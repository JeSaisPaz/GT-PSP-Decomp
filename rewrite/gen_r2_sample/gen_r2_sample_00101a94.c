/* GT PSP EBOOT 0x00101a94 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r2_sample_00101a94(GenObj_r2_sample_arg0_2d6b47 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  gen_callee_00101a18(value->f_48);
  if (value2 == '\0')
  {
    return;
  }
  gen_callee_001019d4(value);
  return;
}
