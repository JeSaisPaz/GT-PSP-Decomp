/* GT PSP EBOOT 0x002f5cb0 - leaf helper */
#include "gen_bulk2_2c_g.h"

s32 gen_2c_g_002f5cb0(GenObj_2c_g_arg0_bed5d0 *value, GenObj_2c_g_arg1_31e67e *object2, u32 value3, s32 value4)
{
  GenFrame_002f5cb0 frame;
  s32 state;
  frame.f_2c = -1;
  if (value3 < value->f_10)
  {
    if (object2->f_0 == 0)
    {
      object2->f_0 = *((s32 *) ((GT_LOAD_P(void, value->f_30) + (value3 * 0x30)) + 0x18));
    }
    if (value4 == 0)
    {
      value4 = value->f_68;
    }
    frame.f_2c = -1;
    frame.f_30 = -1;
    do
    {
      state = gen_callee_0043dd90(value, &frame.f_30, value3, value4, object2, 0);
      if (state == 0)
      {
        return -1;
      }
    }
    while (frame.f_2c < 0);
    object2->f_4 = frame.f_30;
  }
  return frame.f_2c;
}
