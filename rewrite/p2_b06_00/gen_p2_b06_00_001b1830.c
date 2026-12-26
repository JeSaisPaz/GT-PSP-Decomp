/* GT PSP EBOOT 0x001b1830 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b1830(Arg0Object_f72798 *value, u32 value2)
{
  Frame_001b1830 frame;
  s32 state;
  float value_f;
  FUN_001fcfa4(value, value2);
  if (value->u8_158 == '\0')
  {
    state = value->s32_124;
  }
  else
    if (value->s32_120 == 0)
  {
    state = value->s32_124;
  }
  else
  {
    value_f = (float) FUN_00163530(value->s32_120);
    if (value_f < 1.0f)
    {
      value_f = GenAddF(value_f, 0.1f);
      if (1.0f <= value_f)
      {
        value_f = 1.0f;
      }
      FUN_00163538(value_f, value->u32_120);
    }
    state = value->s32_124;
  }
  if (((state != 0) && (value->u8_158 != '\0')) && (((u8) value->s8_159) != '\0'))
  {
    FUN_c500_00325034(gt_fpu_from_bits(value->u32_174), 0.4000000059604645f, ((void *) value) + 0x168);
    frame.slot_30 = value->f32_170;
    FUN_00165d2c(value->u32_120, 0, &frame.slot_30, 0, 0);
    if (value->s32_128 != 0)
    {
      FUN_5a84_0016635c(value->u32_124, &frame.slot_30, &frame.slot_2c, &frame.slot_28, &frame.slot_24);
      frame.slot_20 = GenAddF(frame.slot_24, 8.0f);
      frame.slot_14 = GenSubF(frame.slot_30, 4.0f);
      frame.slot_18 = GenSubF(frame.slot_2c, 4.0f);
      frame.slot_1c = GenAddF(frame.slot_28, 8.0f);
      FUN_5a84_001669c4(value->u32_128, &frame.slot_14, &frame.slot_18, &frame.slot_1c, &frame.slot_20);
    }
  }
  return;
}
