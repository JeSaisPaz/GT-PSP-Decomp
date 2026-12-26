/* GT PSP EBOOT 0x003292cc - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 gen_r6_sample_003292cc(u32 value)
{
  GenFrame_003292cc frame;
  s32 state;
  frame.f_20[0] = 0;
  state = gen_callee_00476828(value, 0x3416102, frame.f_20, 4, 0, 0);
  if (state < 0)
  {
    gen_data_00564cf8 = 7;
  }
  return state;
}
