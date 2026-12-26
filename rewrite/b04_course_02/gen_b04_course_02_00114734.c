/* GT PSP EBOOT 0x00114734 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00114734(Arg0Object_c4a432 *object)
{
  LocalView_b04_course_02_00114734_tmp *object_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c18e0);
  GT_STORE_P(object->ptr_1c , gen_tbl_004c1ad0);
  object->u32_c = 0;
  GT_STORE_P(object->ptr_20 , object);
  object_ptr = FUN_0035e344(0x21b0);
  FUN_00124e24(object_ptr);
  GT_STORE_P(object->ptr_8 , object_ptr);
  GT_STORE_P(object->ptr_c , (void *) object_ptr);
  object_ptr->u8_2180 = 1;
  object->u32_14 = 1;
  object->u8_1b = 0;
  object->u32_10 = 1;
  object->u8_18 = 0;
  object->u8_19 = 0;
  object->u8_1a = 0;
  return;
}
