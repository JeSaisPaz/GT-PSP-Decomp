/* GT PSP EBOOT 0x00009054 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_00009054(GenObj_front_arg0_2111a3 *value, s8 *object2, void *value3, u32 value4)
{
  GenFrame_00009054 frame;
  s32 state;
  void *handle;
  void *handle2;
  handle = GT_LOAD_P(void, value->f_4);
  gen_callee2_00381eb8(&frame.f_2c, ((void *) object2) + ((*object2) == '/'), &frame.f_2f);
  handle2 = gen_callee_0019f348(handle, &frame.f_2c, frame.f_2e, frame.f_28);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  if (((-1) < ((s32) value4)) && (value4 < frame.f_28[0]))
  {
    frame.f_28[0] = value4;
  }
  gen_callee_00375a88(value3, handle2, frame.f_28[0]);
  if (frame.f_2e[0] != '\0')
  {
    gen_callee2_00331254(handle2);
  }
  return frame.f_28[0];
}
