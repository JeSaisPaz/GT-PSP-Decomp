/* GT PSP EBOOT 0x003165e8 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_003165e8(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_003165b4(gen_arru8_0056496c);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_003163f4(gen_arru8_0056496c);
    return;
  }
  return;
}
