/* GT PSP EBOOT 0x001b08e0 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b08e0(Arg0Object_f9f745 *value, u32 value2)
{
  Frame_001b08e0 frame;
  s32 state;
  float value_f;
  state = value->s32_22c;
  if (state == 0)
  {
    value->f32_234 = GenBitsF32((u32) 0);
  }
  else
    if (value->u8_230 == '\0')
  {
    value_f = FUN_00234c1c(state);
    value->f32_234 = value_f;
  }
  else
  {
    value_f = FUN_00234be0(state);
    value->f32_234 = value_f;
  }
  frame.slot_40 = value->f32_234;
  frame.slot_3c = 0x3f800000;
  FUN_fixa0436c_00164f20(value, &frame.slot_40);
  frame.slot_38 = value->f32_234;
  frame.slot_2c = 0x3f800000;
  frame.slot_34 = 0;
  frame.slot_30 = frame.slot_38;
  FUN_fixddb60b_001dc550(value, 1, &frame.slot_38);
  FUN_fixddb60b_001dc550(value, 2, &frame.slot_30);
  FUN_001dc620(value, value2);
  return;
}
