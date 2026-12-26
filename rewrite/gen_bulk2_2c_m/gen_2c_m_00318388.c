/* GT PSP EBOOT 0x00318388 - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_00318388(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00318548(gen_arru32_00564a30);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_003187a8(gen_arru32_00564a30);
    return;
  }
  return;
}
