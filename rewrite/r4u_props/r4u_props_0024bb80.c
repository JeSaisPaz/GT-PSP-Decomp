/* GT PSP EBOOT 0x0024bb80 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024bb80(R4uObj_0024bb80_value *value, u32 value2, u32 value3)
{
  R4uFrame_0024bb80 frame;
  s32 state;
  s32 state2;
  u32 word;
  u32 word2;
  u32 offset;
  state = r4u_callee2_0024b8b4(gt_u32_from_ptr(value), value2, value3);
  if (state == 0)
  {
    word2 = 0;
  }
  else
  {
    state2 = sceFontGetFontInfo(state, frame.f_120);
    word2 = 0;
    if (state2 == 0)
    {
      r4u_callee_0024b76c(value, state);
      offset = frame.f_d0 & 0xff;
      value->f_6 = ((s8) ((s32) frame.f_f0)) + '\x01';
      value->f_5 = frame.f_ce;
      value->f_4 = (s8) frame.f_d0;
      value->f_7 = ((s8) ((s32) (-frame.f_ec))) + '\x01';
      if ((frame.f_d0 & 3) != 0)
      {
        do
        {
          word = offset + 1;
          offset = word & 0xff;
        }
        while ((word & 3) != 0);
        value->f_4 = (s8) word;
      }
      word2 = 1;
      value->f_12 = ((((s16) (offset >> 1)) * ((u16) value->f_5)) + 0xf) & 0xfff0;
    }
  }
  return word2;
}
