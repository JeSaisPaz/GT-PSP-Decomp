/* GT PSP EBOOT 0x00316d88 - leaf helper */
#include "gen_bulk2_2c_m.h"

u8 *gen_2c_m_00316d88(u8 *object, s16 *object2)
{
  s16 state;
  u8 *handle;
  state = *object2;
  handle = object;
  while (state != 0)
  {
    object2 = object2 + 1;
    handle = gen_callee_00316c90(handle, (u16) state, 1);
    state = *object2;
  }

  *handle = 0;
  return object;
}
