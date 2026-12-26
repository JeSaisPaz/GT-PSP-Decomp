/* GT PSP EBOOT 0x0031b3a8 - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031b3a8(void *value)
{
  GenFrame_0031b3a8 frame;
  s8 state;
  void *handle;
  s32 state2;
  do
  {
    handle = gen_callee3_0031b67c(value, frame.f_20);
    state2 = gen_callee_0031b4dc(handle);
    state = gen_callee_0031b4f4(value, handle, frame.f_20[0]);
  }
  while (state != '\x01');
  return (u8) (state2 == 0);
}
