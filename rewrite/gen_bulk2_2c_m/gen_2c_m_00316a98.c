/* GT PSP EBOOT 0x00316a98 - leaf helper */
#include "gen_bulk2_2c_m.h"

u32 gen_2c_m_00316a98(s8 value)
{
  u8 word;
  gen_callee_003304e0(gen_arru8_005649e4);
  word = gen_u8_00564a2e;
  gen_u8_00564a2e = value;
  if ((gen_u8_00564a2d != '\0') && (value == '\0'))
  {
    gen_callee_003169e4();
  }
  gen_callee_0033057c(gen_arru8_005649e4);
  return (u8) (word);
}
