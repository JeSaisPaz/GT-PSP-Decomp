/* GT PSP EBOOT 0x00116660 - leaf helper */
#include "b04_course_02.h"
void *gen_b04_course_02_00116660(Arg0Object_f98adb *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  GT_LOAD_FN(Vcall_00116660_1, GT_LOAD_P(Vtable_00116660_object, object->ptr_0)->ptr_44)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6);
  return FUN_001222ec(GT_LOAD_P(s32, object->ptr_1f8));
}
