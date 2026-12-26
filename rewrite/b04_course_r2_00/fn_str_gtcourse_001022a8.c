/* GT PSP EBOOT 0x001022a8 - leaf helper */
#include "b04_course_r2_00.h"
void fn_str_gtcourse_001022a8(s32 value, s32 value2)
{
  LocalView_b04_course_r2_00_001022a8_tmp *object_ptr;
  void *aux_ptr;
  if ((value == 1) && (value2 == 0xffff))
  {
    object_ptr = FUN_003b94a4();
    aux_ptr = FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049d660);
  }
  return;
}
