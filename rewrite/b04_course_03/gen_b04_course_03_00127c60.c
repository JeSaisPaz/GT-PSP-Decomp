/* GT PSP EBOOT 0x00127c60 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_00127c60(Arg0Object_60276b *object, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
  LocalView_b04_course_03_00127c60_ptr *object_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2740);
  object_ptr = GT_LOAD_P(void, object->voidptr_264);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_00127c60_1, GT_LOAD_P(Vtable_00127c60_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_260, gt_ptr_from_u32(value3), fvalue4);
    object->u32_264 = 0;
    object->u32_260 = 0;
  }
  return FUN_0031e550(object);
}
