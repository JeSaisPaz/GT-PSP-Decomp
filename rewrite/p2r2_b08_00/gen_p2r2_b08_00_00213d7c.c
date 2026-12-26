/* GT PSP EBOOT 0x00213d7c - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00213d7c(Arg0Object_1e35fa *object, u32 value2)
{
  Frame_00213d7c frame;
  s32 offset;
  float value_f;
  FUN_00213cac(object, value2, &frame.slot_2c, &frame.slot_28);
  FUN_00213cd8(object, value2, &frame.slot_24, &frame.slot_20, &frame.slot_1c, frame.slot_18);
  FUN_00213d50(object, value2, &frame.slot_30, frame.slot_2f);
  frame.slot_2c = GenAddF((float) (frame.slot_24 + frame.slot_20), frame.slot_2c);
  frame.slot_28 = GenAddF((float) (frame.slot_1c + frame.slot_18[0]), frame.slot_28);
  if (GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00213d7c_1, object->ptr_0)->f32_10 < frame.slot_2c)
  {
    GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00213d7c_1, object->ptr_0)->f32_10 = frame.slot_2c;
    value_f = (float) object->f32_4;
  }
  else
  {
    value_f = (float) object->f32_4;
  }
  object->f32_4 = GenAddF(value_f, frame.slot_2c);
  if (((float) object->f32_8) < frame.slot_28)
  {
    object->f32_8 = frame.slot_28;
  }
  if (frame.slot_30 == '\0')
  {
    offset = object->s32_c;
  }
  else
  {
    GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00213d7c_1, object->ptr_0)->s32_c = GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00213d7c_1, object->ptr_0)->s32_c + 1;
    offset = object->s32_c;
  }
  object->s32_c = offset + 1;
  return;
}
