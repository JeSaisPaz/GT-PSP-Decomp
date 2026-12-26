/* GT PSP EBOOT 0x0011a93c - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_0011a93c(u32 value, Arg1Object_d55e13 *value2, Arg2Object_8de780 *value3)
{
  Frame_0011a93c frame;
  u32 result;
  s32 offset;
  float value_f;
  float scale_f;
  value_f = value2->f32_218;
  scale_f = GenDivF(value_f, 660.0f);
  if (value2->s32_224 < 0)
  {
    result = FUN_4218_0031ad60(gen_arrs32_004ee8a8);
    FUN_6e44_0031aff8(result);
    value_f = value2->f32_218;
    value2->u32_224 = 0;
  }
  if (30.0f <= value_f)
  {
    offset = FUN_00114148(gt_ptr_from_u32(value3->u32_5c8));
    value_f = value2->f32_218;
    if (offset != 0)
    {
      value2->u8_22c = 1;
    }
  }
  if ((value_f < 180.0f) || (value2->u8_22c == '\0'))
  {
    if (value_f < 660.0f)
      goto label_1;
    offset = value2->s32_21c;
  }
  else
  {
    offset = value2->s32_21c;
  }
  value2->u32_220 = 0;
  value2->s32_21c = offset + 1;
  FUN_caf3_001241e4(value2->u32_1e0, 3);
  label_1:
  if (1.0f < scale_f)
  {
    scale_f = 1.0f;
  }

  offset = value2->s32_224;
  frame.slot_5c = ((u32 *) gen_arru8_004ee270)[offset * 0x12];
  frame.slot_3c = ((u32 *) gen_arru8_004ee290)[offset * 0x12];
  frame.slot_70 = ((u32 *) gen_arru8_004ee25c)[offset * 0x12];
  frame.slot_60 = ((u32 *) gen_arru8_004ee26c)[offset * 0x12];
  frame.slot_4c = ((u32 *) gen_arru8_004ee280)[offset * 0x12];
  frame.slot_48 = ((u32 *) gen_arru8_004ee284)[offset * 0x12];
  frame.slot_40 = ((u32 *) gen_arru8_004ee28c)[offset * 0x12];
  frame.slot_6c = ((u32 *) gen_arru8_004ee260)[offset * 0x12];
  frame.slot_68 = ((u32 *) gen_arru8_004ee264)[offset * 0x12];
  frame.slot_64 = ((u32 *) gen_arru8_004ee268)[offset * 0x12];
  frame.slot_50 = ((u32 *) gen_arru8_004ee27c)[offset * 0x12];
  frame.slot_44 = ((u32 *) gen_arru8_004ee288)[offset * 0x12];
  frame.slot_38 = ((u32 *) gen_arru8_004ee294)[offset * 0x12];
  frame.slot_34 = ((u32 *) gen_arru8_004ee298)[offset * 0x12];
  frame.slot_58 = *((u32 *) (((u8 *) gen_arru32_004ee274) + (offset * 0x48)));
  frame.slot_54 = ((u32 *) gen_arru8_004ee278)[offset * 0x12];
  frame.slot_30 = *((u32 *) (((u8 *) gen_arru32_004ee29c) + (offset * 0x48)));
  frame.slot_2c = ((u32 *) gen_arru8_004ee2a0)[offset * 0x12];
  FUN_0011a2a8(scale_f, value, value2, &frame.slot_70);
  return value;
}
