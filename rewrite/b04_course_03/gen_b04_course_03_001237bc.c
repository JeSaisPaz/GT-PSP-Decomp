/* GT PSP EBOOT 0x001237bc - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_001237bc(void *object1)
{
  LocalView_b04_course_03_001237bc_ptr *object_ptr;
  object_ptr = FUN_e85b_001237b4(object1);
  return GT_LOAD_FN(Vcall_001237bc_1, GT_LOAD_P(Vtable_001237bc_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
}
