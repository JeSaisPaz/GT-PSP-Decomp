/* GT PSP EBOOT 0x003184a4 - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_003184a4(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00318548(gen_arru32_00564a70);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_003187a8(gen_arru32_00564a70);
    return;
  }
  return;
}
