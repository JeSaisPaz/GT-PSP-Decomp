/* GT PSP EBOOT 0x00106fc0 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00106fc0(Arg0Object_63b0e9 *object)
{
  LocalView_b04_course_r2_00_00106fc0_ptr *object_ptr;
  object_ptr = GT_LOAD_P(void, object->voidptr_4);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_00106fc0_1, GT_LOAD_P(Vtable_00106fc0_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_0);
    object->u32_0 = 0;
    object->u32_4 = 0;
  }
  return;
}
