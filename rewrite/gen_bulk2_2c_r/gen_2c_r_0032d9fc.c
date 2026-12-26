/* GT PSP EBOOT 0x0032d9fc - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032d9fc(void)
{
  GenFrame_0032d9fc frame;
  s32 state;
  u32 word;
  state = gen_callee_00476ef0(frame.f_20);
  if (state < 0)
  {
    word = 3;
    if (state != (-0x7fbef4f8))
    {
      word = 0;
    }
  }
  else
  {
    word = 1;
    if (((frame.f_20[0] != 1) && ((word = 2, frame.f_20[0] != 2))) && ((word = 4, frame.f_20[0] == 0)))
    {
      word = 0;
    }
  }
  return word;
}
