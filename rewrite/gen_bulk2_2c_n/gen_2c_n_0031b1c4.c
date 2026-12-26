/* GT PSP EBOOT 0x0031b1c4 - leaf helper */
#include "gen_bulk2_2c_n.h"

void gen_2c_n_0031b1c4(void *value, void *value2)
{
  GenFrame_0031b1c4 frame;
  s8 state;
  void *handle;
  s32 state2;
  handle = gen_callee_0031b4e8(value2);
  gen_callee_0031b6d8(value2, 0, handle);
  do
  {
    while (1)
    {
      do
      {
        handle = gen_callee_0031b67c(value, &frame.f_30);
        state2 = gen_callee2_0031b67c(handle, frame.f_2c);
        state = gen_callee_0031b4f4(value, handle, frame.f_30);
      }
      while (state == '\0');
      if (state2 == 0)
        break;
      gen_callee_0031b5dc(value, handle, state2, frame.f_30, frame.f_30 + 1);
    }

    state = gen_callee2_0031b5dc(handle, 0, value2, frame.f_2c[0], frame.f_2c[0] + 1);
  }
  while (state == '\0');
  gen_callee3_0031b5dc(value, handle, value2, frame.f_30, frame.f_30 + 1);
  return;
}
