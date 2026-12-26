/* GT PSP EBOOT 0x00114498 - leaf helper */
#include "p2r5_b04_00.h"
u32 p2r5_p2r5_b04_00_00114498(void *value, s32 value2, Arg2Object_c76783 *object3, Arg3Object_0e669a *object4)
{
  Frame_00114498 frame;
  u32 result;
  float value_f;
  float scale_f;
  float ratio_f;
  result = *((u32 *) (((value2 * 4) + value) + 8));
  ratio_f = object3->f32_8;
  scale_f = object3->f32_0;
  value_f = object3->f32_4;
  FUN_00123a88(frame.slot_70, result);
  frame.slot_c4 = 1.0f;
  frame.slot_d0 = scale_f;
  frame.slot_cc = value_f;
  frame.slot_c8 = ratio_f;
  FUN_b23f_00346774(frame.slot_c0, frame.slot_70, &frame.slot_d0);
  FUN_00124d74(frame.slot_b0, result);
  FUN_b23f_00346774(&frame.slot_d0, frame.slot_b0, frame.slot_c0);
  if (frame.slot_c8 < 0.0f)
  {
    object4->f32_4 = 0.0f;
    object4->f32_0 = 0.0f;
  }
  else
  {
    object4->f32_0 = GenAddF(GenMulF(GenDivF(frame.slot_d0, frame.slot_c4), 0.5f), 0.5f);
    object4->f32_4 = GenSubF(0.5f, GenMulF(GenDivF(frame.slot_cc, frame.slot_c4), 0.5f));
  }
  return (u8) (frame.slot_c8 >= 0.0f);
}
