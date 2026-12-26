/* GT PSP EBOOT 0x00013a68 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcalendar_00013a68(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee_0031c95c(gen_arru32_004deaa4, gen_arru8_00483dd0, 5);
    gen_callee_0031c95c(gen_arru32_004dea9c, gen_arru8_00483da8, 5);
    gen_callee2fix1_0028e114(gen_arru32_004dea80, gen_str_00494d3c, 0x1c, gen_func_00013a1c, gen_code_00014c2c, gen_code_00013a40);
    return;
  }
  return;
}
