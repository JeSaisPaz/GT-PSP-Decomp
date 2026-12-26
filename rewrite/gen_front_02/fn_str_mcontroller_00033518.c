/* GT PSP EBOOT 0x00033518 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcontroller_00033518(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_calleefix1_0028e114(gen_arru32_004debe4, gen_str_00497a20, 0x14, gen_func_00033400, gen_code_00033da4, gen_code_00033424);
    return;
  }
  return;
}
