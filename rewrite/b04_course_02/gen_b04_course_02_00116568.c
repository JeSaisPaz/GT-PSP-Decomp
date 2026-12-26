/* GT PSP EBOOT 0x00116568 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00116568(Arg0Object_c019ec *object)
{
  LocalView_b04_course_02_00116568_ptr *object_ptr;
  object_ptr = GT_LOAD_P(void, object->voidptr_1f8);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1bf0);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_00116568_1, GT_LOAD_P(Vtable_00116568_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
    object->u32_1f8 = 0;
  }
  FUN_00121ff8(object);
  return;
}
