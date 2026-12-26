/* GT PSP EBOOT 0x0005a360 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_stereoviewstate_0005a360(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_9c0d87_0010574c(gen_arru8_004ded90);
      gen_callee_05a2df_00384cd4(gen_arru32_004ded7c, gen_str_0049b58c, gen_arru8_004ded90);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_03448f_00384dac(gen_arru32_004ded7c);
    return;
  }
  return;
}
