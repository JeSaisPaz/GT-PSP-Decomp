/* GT PSP EBOOT 0x002f56c0 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f56c0(GenObj_2c_g_arg0_192ee9 *value, s32 value2, s32 value3, GenObj_2c_g_arg3_2111a3 *value4)
{
  GenFrame_002f56c0 frame;
  s32 state;
  if (value3 < ((s32) ((u32) value->f_10)))
  {
    if ((value4 != 0) && ((state = *((s32 *) ((((value2 * 4) + (value3 * 0x30)) + GT_LOAD_P(void, value->f_30)) + 0x20)), (-1) < state)))
    {
      frame.f_20[0] = value->f_64;
      gen_callee_002f40a8(frame.f_20, value4);
      gen_callee_002f2474(frame.f_20, state, GT_LOAD_P(void, value4->f_4));
    }
  }
  return;
}
