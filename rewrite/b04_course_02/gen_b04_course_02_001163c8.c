/* GT PSP EBOOT 0x001163c8 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_001163c8(Arg0Object_0699b5 *object, u32 value2, u32 value3)
{
  LocalView_b04_course_02_001163c8_ptr *object_ptr;
  object_ptr = GT_LOAD_P(void, object->voidptr_204);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1ae8);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001163c8_1, GT_LOAD_P(Vtable_001163c8_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
    object->u32_204 = 0;
  }
  GT_STORE_P(object->ptr_20c , gen_tbl_004c2130);
  GT_STORE_P(object->ptr_3cc , gen_tbl_004c2130);
  GT_STORE_P(object->ptr_3a0 , gen_tbl_004c2130);
  GT_STORE_P(object->ptr_374 , gen_tbl_004c2130);
  GT_STORE_P(object->ptr_348 , gen_tbl_004c2130);
  GT_STORE_P(object->ptr_31c , gen_tbl_004c2130);
  GT_STORE_P(object->ptr_2f0 , gen_tbl_004c2130);
  GT_STORE_P(object->ptr_2c4 , gen_tbl_004c2130);
  GT_STORE_P(object->ptr_294 , gen_tbl_004c2130);
  GT_STORE_P(object->ptr_268 , gen_tbl_004c2130);
  GT_STORE_P(object->ptr_238 , gen_tbl_004c2130);
  FUN_00121ff8(object);
  FUN_00360654(object);
  return;
}
