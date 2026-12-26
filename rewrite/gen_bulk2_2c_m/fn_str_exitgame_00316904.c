/* GT PSP EBOOT 0x00316904 - leaf helper */
#include "gen_bulk2_2c_m.h"

void fn_str_exitgame_00316904(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00415c20(gen_arru32_00564a0c, gen_str_004b1344);
      gen_callee_00324dcc(gen_arru8_005649e4);
      gen_callee_00415cec(gen_arru32_005649d0, gen_str_004b1354, 0);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00415db8(gen_arru32_005649d0);
    gen_callee_00324dc4(gen_arru8_005649e4);
    gen_callee_00415c60(gen_arru32_00564a0c);
    return;
  }
  return;
}
