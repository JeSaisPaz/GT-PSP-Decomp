/* GT PSP EBOOT 0x001220d8 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_001220d8(Arg0Object_18caf3 *object)
{
  object->s32_1f4 = 0;
  return GT_LOAD_FN(Vcall_001220d8_1, GT_LOAD_P(Vtable_001220d8_object, object->ptr_0)->ptr_44)(object);
}
