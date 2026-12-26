/* GT PSP EBOOT 0x000f1d20 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f1d20(float value_float, float value2_float, u32 value3, Arg3Object_dcc0bc *object4, Arg4Object_5f8e73 *object5, Arg5Object_b293d0 *object6)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  Frame_000f1d20 frame;
  s32 state;
  (void) value3;
  state = FUN_000f1c8c(value3);
  if (state != 0)
  {
    frame.slot_40 = object4->f32_4;
    frame.slot_44 = object4->f32_0;
    frame.slot_50 = object5->u32_0;
    frame.slot_34 = object6->u32_0;
    frame.slot_3c = object4->f32_8;
    frame.slot_4c = object5->u32_4;
    frame.slot_48 = object5->u32_8;
    frame.slot_30 = object6->u32_4;
    frame.slot_2c = object6->u32_8;
    frame.slot_28 = object6->u32_c;
    frame.slot_38 = 0x3f800000;
    FUN_000f2dfc(gt_fpu_from_bits(value), gt_fpu_from_bits(value2), state, &frame.slot_44, &frame.slot_50, &frame.slot_34);
  }
  return;
}
