/* GT PSP EBOOT 0x001136ec - leaf helper */
#include "b04_course_02.h"
Arg0Object_c76783 *gen_b04_course_02_001136ec(Arg0Object_c76783 *object, Arg1Object_4a88f8 *value2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  Frame_001136ec frame;
  LocalView_b04_course_02_001136ec_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_b04_course_02_001136ec_ptr, value2->ptr_4);
  if (object_ptr == 0)
  {
    object->f32_0 = GenBitsF32((u32) 0);
    object->f32_4 = GenBitsF32((u32) 0);
    object->f32_8 = GenBitsF32((u32) 0);
  }
  else
  {
    GT_LOAD_FN(Vcall_001136ec_1, GT_LOAD_P(Vtable_001136ec_ptr, object_ptr->ptr_0)->ptr_58)(object_ptr, &frame.slot_20, gt_ptr_from_u32(value3), value4, value5, fvalue6);
    object->f32_4 = GenBitsF32((u32) frame.slot_1c);
    object->f32_0 = GenBitsF32((u32) frame.slot_20);
    object->f32_8 = GenBitsF32((u32) frame.slot_18);
  }
  return object;
}
