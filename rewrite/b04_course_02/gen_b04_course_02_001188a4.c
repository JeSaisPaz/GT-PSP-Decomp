/* GT PSP EBOOT 0x001188a4 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_001188a4(Arg0Object_1ef92d *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  GT_LOAD_FN(Vcall_001188a4_1, GT_LOAD_P(Vtable_001188a4_object, object->ptr_0)->ptr_44)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6);
  object->f32_200 = GenBitsF32((u32) (-0x3d4c0000));
  object->s32_1fc = 0;
  object->f32_20c = GenBitsF32((u32) 0x43b40000);
  object->s32_208 = 0;
  object->f32_218 = GenBitsF32((u32) 0x41200000);
  object->s32_214 = 0;
  object->s32_1f8 = 0;
  object->s32_204 = 0;
  object->s32_23c = 0;
  object->s32_210 = 0;
  object->s32_238 = 0;
  return;
}
