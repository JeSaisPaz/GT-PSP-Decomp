/* GT PSP EBOOT 0x0033053c - leaf helper */
#include "gen_bulk2_2c_s.h"

u32 gen_2c_s_0033053c(u32 value)
{
  s32 state;
  state = gen_callee_00476890(value, 1);
  return (u8) ((state != (-0x7ffdfe3c)) && (state != (-0x7ffdfe35)));
}
