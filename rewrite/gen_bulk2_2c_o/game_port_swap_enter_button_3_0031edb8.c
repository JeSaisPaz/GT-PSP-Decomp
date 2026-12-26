/* GT PSP EBOOT 0x0031edb8 - leaf helper */
#include "gen_bulk2_2c_o.h"

void game_port_swap_enter_button_3_0031edb8(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00415c20(gen_arru32_00564c74, gen_str_004b13cc);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00415c60(gen_arru32_00564c74);
    return;
  }
  return;
}
