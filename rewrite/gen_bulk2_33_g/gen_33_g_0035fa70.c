/* GT PSP EBOOT 0x0035fa70 - leaf helper */
#include "gen_bulk2_33_g.h"

u32 gen_33_g_0035fa70(GenObj_33_g_arg0_402260 *value, void *value2, u32 value3, s32 value4)
{
  GenFrame_0035fa70 frame;
  void *handle;
  s32 state;
  void *handle2;
  handle2 = ((void *) (((void *) GT_LOAD_P(void, value->f_c)) - value4)) + (-1);
  frame.f_20[0] = value3;
  do
  {
    handle2 = gen_callee_0035f614(handle2, frame.f_30);
    if (frame.f_30[0] == 0)
    {
      return 0;
    }
    handle = gen_callee_0035f924(value, frame.f_30[0]);
    state = gen_callee_0035f9d8(handle, value2, frame.f_20);
  }
  while (state == 0);
  return 1;
}
