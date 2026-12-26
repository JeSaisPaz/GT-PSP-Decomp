/* GT PSP EBOOT 0x00118768 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00118768(Arg0Object_974dc9 *object, s32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  GT_LOAD_FN(Vcall_00118768_1, GT_LOAD_P(Vtable_00118768_object, object->ptr_0)->ptr_44)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, value6, fvalue7, fvalue8);
  object->s32_230 = value2;
  object->s32_224 = -1;
  object->s32_218 = 0;
  object->s32_21c = 0;
  object->s32_228 = 0;
  object->u8_22c = 0;
  return;
}
