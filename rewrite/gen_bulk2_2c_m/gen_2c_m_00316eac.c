/* GT PSP EBOOT 0x00316eac - leaf helper */
#include "gen_bulk2_2c_m.h"

s16 *gen_2c_m_00316eac(s16 *object, u32 value2, s32 value3)
{
  GenFrame_00316eac frame;
  s16 state;
  s16 *cursor;
  cursor = object;
  frame.f_20[0] = value2;
  do
  {
    if (value3 < 1)
    {
      return object;
    }
    value3 = value3 + (-1);
    state = gen_callee_00316e1c(frame.f_20, 1);
    *cursor = state;
    cursor = cursor + 1;
  }
  while (state != 0);
  return 0;
}
