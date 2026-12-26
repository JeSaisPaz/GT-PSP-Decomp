/* GT PSP EBOOT 0x00316890 - leaf helper */
#include "gen_bulk2_2c_m.h"

u32 gen_2c_m_00316890(void)
{
  s32 state;
  while (state = gen_callee_00316844(), state == 0)
  {
    gen_callee_0032a064();
  }

  return state;
}
