/* GT PSP EBOOT 0x00319cb8 - leaf helper */
#include "gen_bulk2_2c_n.h"

void fn_str_application_00319cb8(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00319dec(gen_arru32_00564aac, gen_arru8_00564ac4, gen_str_004b1368, 0);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00319e1c(gen_arru8_00564aac);
    return;
  }
  return;
}
