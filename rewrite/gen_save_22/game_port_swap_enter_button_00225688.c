/* GT PSP EBOOT 0x00225688 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void game_port_swap_enter_button_00225688(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_0eb7a1_003d6fb4(gen_arru32_004f2558, gen_str_004a79e0, 0);
      gen_callee_b6e63f_00415c20(gen_arru32_004f2540, gen_str_004a79ec);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_c2ec69_00415c60(gen_arru32_004f2540);
    gen_callee_855dfc_003d7080(gen_arru32_004f2558);
    return;
  }
  return;
}
