/* GT PSP EBOOT 0x000629f8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000629f8(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_data_004dee10 = 0;
      gen_data_004dee04 = 1.0f;
      gen_data_004dee08 = 0;
      gen_data_004dee0c = 0;
      gen_data_004dedf4 = 0;
      gen_data_004dedf8 = 0;
      gen_data_004dedfc = 1.0f;
      gen_data_004dee00 = 1.0f;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_118370_00355adc(gen_data_004dee0c);
    gen_data_004dee10 = 0;
    gen_data_004dee0c = 0;
  }
  return;
}
