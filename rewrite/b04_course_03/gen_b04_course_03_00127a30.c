/* GT PSP EBOOT 0x00127a30 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00127a30(Arg0Object_f0cc04 *value, Arg1Object_205009 *object2, u32 value3)
{
  void *aux_ptr;
  LocalView_b04_course_03_00127a30_ptr *object_ptr;
  s8 *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  temp_ptr = thunk_FUN_0031ccac(value3);
  call_ptr = FUN_0031d938(temp_ptr);
  GT_STORE_P(value->ptr_2c , call_ptr);
  object_ptr = GT_LOAD_P(LocalView_b04_course_03_00127a30_ptr, value->ptr_260);
  data_ptr = (void *) GT_LOAD_FN(Vcall_00127a30_1, GT_LOAD_P(Vtable_00127a30_object2, object2->ptr_0)->ptr_14)(object2, value3);
  GT_STORE_P(object_ptr->ptr_0 , data_ptr);
  GT_LOAD_P(LocalView_b04_course_03_00127a30_ptr, value->ptr_260)->u32_98 = value3;
  return;
}
