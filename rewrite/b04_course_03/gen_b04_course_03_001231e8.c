/* GT PSP EBOOT 0x001231e8 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_001231e8(Arg0Object_aefdfa *value)
{
  LocalView_b04_course_03_001231e8_ptr *object_ptr;
  LocalView_b04_course_03_001231e8_tmp *item_ptr;
  item_ptr = (void *) value;
  do
  {
    GT_LOAD_FN(Vcall_001231e8_1, GT_LOAD_P(Vtable_001231e8_obj1, ((LocalView_b04_course_03_001231e8_obj1 *) GT_LOAD_P(LocalView_b04_course_03_001231e8_ptr, item_ptr->ptr_1f70))->ptr_0)->ptr_c)(((LocalView_b04_course_03_001231e8_obj1 *) GT_LOAD_P(LocalView_b04_course_03_001231e8_ptr, item_ptr->ptr_1f70)));
    object_ptr = (void *) (&item_ptr->ptr_1f70);
    item_ptr = ((void *) item_ptr) + 4;
    GT_STORE_P(GT_LOAD_P(LocalView_b04_course_03_NestedView_001231e8_1, object_ptr->ptr_0)->ptr_1e0 , value);
  }
  while ((((void *) value) + 0x34) != item_ptr);
  value->u32_1300 = 1;
  GT_STORE_P(value->ptr_efc , ((void *) value) + 0x4e0);
  FUN_00123148(value, 0);
  value->u8_1fce = 1;
  value->u32_1fb8 = 0;
  value->u32_1fb0 = 0;
  value->u32_1fc8 = 0;
  value->u8_1fcc = 0;
  value->u8_1fcd = 0;
  return;
}
