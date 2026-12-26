/* GT PSP EBOOT 0x00122ae0 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00122ae0(Arg0Object_e37be4 *object, u32 value2, u32 value3, u32 value4)
{
  Frame_00122ae0 frame;
  FUN_00122008(((void *) object) + 0x10);
  object->f32_b0 = object->f32_50;
  object->f32_b4 = object->f32_54;
  object->f32_b8 = object->f32_58;
  object->f32_bc = object->f32_5c;
  object->s32_1f4 = object->s32_1f4 + 1;
  GT_LOAD_FN(Vcall_00122ae0_1, GT_LOAD_P(Vtable_00122ae0_object, object->ptr_0)->ptr_48)(object, value2, value3, value4);
  if (((s8) object->u8_c0) == '\0')
  {
    frame.slot_34 = object->f32_5c;
    frame.slot_38 = object->f32_58;
    frame.slot_40 = object->f32_50;
    frame.slot_3c = object->f32_54;
    FUN_6769_003468d4(&frame.slot_40, &frame.slot_40, &object->f32_b0);
    frame.slot_30 = frame.slot_40;
    frame.slot_2c = frame.slot_3c;
    frame.slot_28 = frame.slot_38;
    frame.slot_24 = frame.slot_34;
    FUN_c667_003466d4(gen_fdata_004d9d68, &frame.slot_30);
    object->f32_70 = frame.slot_30;
    object->f32_7c = frame.slot_24;
    object->f32_74 = frame.slot_2c;
    object->f32_78 = frame.slot_28;
  }
  else
  {
    object->f32_70 = GenBitsF32((u32) 0);
    object->f32_7c = GenBitsF32((u32) 0);
    object->f32_74 = GenBitsF32((u32) 0);
    object->f32_78 = GenBitsF32((u32) 0);
  }
  return;
}
