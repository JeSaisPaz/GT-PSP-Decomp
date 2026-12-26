/* GT PSP EBOOT 0x0003d784 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mreplayinfo_0003d784(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_calleefix1_0028e114(gen_arru32_004dec24, gen_str_00498528, 0x1c, gen_func_0003d744, gen_code_0003ecac, gen_code_0003d768);
    return;
  }
  return;
}
