/* GT PSP EBOOT 0x0032f328 - leaf helper */
#include "gen_bulk2_2c_s.h"

void game_port_swap_enter_button_2_0032f328(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00415cec(gen_arru32_005651f0, gen_str_004b14c0, 0);
      gen_callee_0032f1b0(gen_arru8_005651d8);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00330da0(gen_arru8_005651d8);
    gen_callee_00415db8(gen_arru32_005651f0);
    return;
  }
  return;
}
