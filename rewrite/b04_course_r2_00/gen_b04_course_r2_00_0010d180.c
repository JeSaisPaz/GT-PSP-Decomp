/* GT PSP EBOOT 0x0010d180 - leaf helper */
#include "b04_course_r2_00.h"
s8 *gen_b04_course_r2_00_0010d180(Arg0Object_035df6 *object)
{
  LocalView_b04_course_r2_00_0010d180_ptr *object_ptr;
  s32 index;
  s8 *aux_ptr;
  object_ptr = (void *) GT_LOAD_FN(Vcall_0010d180_1, GT_LOAD_P(Vtable_0010d180_object, object->ptr_0)->ptr_40)(object);
  object_ptr = (void *) GT_LOAD_FN(Vcall_0010d180_2, GT_LOAD_P(Vtable_0010d180_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
  index = GT_LOAD_FN(Vcall_0010d180_3, GT_LOAD_P(Vtable_0010d180_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
  aux_ptr = (void *) gen_str_0049d8e4;
  if (index < 0x10)
  {
    aux_ptr = (void *) GT_LOAD_P(u8, gen_tbl_004d98a4[index]);
  }
  return aux_ptr;
}
