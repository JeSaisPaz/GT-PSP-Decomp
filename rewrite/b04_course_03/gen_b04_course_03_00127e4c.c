/* GT PSP EBOOT 0x00127e4c - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00127e4c(Arg0Object_4e72b0 *object)
{
  LocalView_b04_course_03_00127e4c_tmp *aux_ptr;
  LocalView_b04_course_03_00127e4c_ptr *object_ptr;
  LocalView_b04_course_03_00127e4c_tmp *item_ptr;
  object_ptr = (void *) (&object->ptr_260);
  FUN_0031e5fc(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2740);
  item_ptr = FUN_0035e344(0x9c);
  FUN_0012591c(((void *) item_ptr) + 4);
  thunk_FUN_0012774c(((void *) item_ptr) + 0x78);
  item_ptr->u32_90 = 0;
  item_ptr->u32_94 = 0;
  GT_STORE_P(object->ptr_260 , (void *) item_ptr);
  if ((gen_u8_00572a18 == '\0') && ((item_ptr = FUN_4788_0036041c(gen_arrs8_00572a18), item_ptr != 0)))
  {
    GT_STORE_P(gen_ptr_00572a20 , (GT_PTR32(void) *) gen_tbl_004c2768);
    FUN_00360494(gen_arru8_00572a18);
  }
  GT_STORE_P(object->ptr_264 , gen_arru8_00572a20);
  GT_LOAD_P(LocalView_b04_course_03_NestedView_00127e4c_1, object_ptr->ptr_0)->u32_0 = 0;
  FUN_00125980((LocalView_b04_course_03_NestedView_00127e4c_1 *) (((u8 *) GT_LOAD_P(LocalView_b04_course_03_NestedView_00127e4c_1, object_ptr->ptr_0)) + 4));
  FUN_0031cba0((LocalView_b04_course_03_NestedView_00127e4c_1 *) (((u8 *) GT_LOAD_P(LocalView_b04_course_03_NestedView_00127e4c_1, object_ptr->ptr_0)) + 64));
  FUN_0031cba0((LocalView_b04_course_03_NestedView_00127e4c_1 *) (((u8 *) GT_LOAD_P(LocalView_b04_course_03_NestedView_00127e4c_1, object_ptr->ptr_0)) + 92));
  GT_LOAD_P(LocalView_b04_course_03_NestedView_00127e4c_1, object_ptr->ptr_0)->u32_98 = 0xffffffff;
  return;
}
