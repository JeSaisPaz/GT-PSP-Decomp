/* GT PSP EBOOT 0x001029ac - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_001029ac(Arg0Object_141995 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  LocalView_b04_course_r2_00_001029ac_tmp *object_ptr;
  LocalView_b04_course_r2_00_001029ac_ptr *item_ptr;
  object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_001029ac_tmp, object->ptr_0);
  item_ptr = GT_LOAD_P(void, object_ptr->voidptr_18);
  object_ptr->u32_14 = 0;
  object_ptr->u32_18 = 0;
  if ((item_ptr != 0) && ((object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_001029ac_tmp, item_ptr->ptr_4), GT_STORE_P(item_ptr->ptr_4 , ((void *) object_ptr) + (-1)), object_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_001029ac_1, GT_LOAD_P(Vtable_001029ac_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
    object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_001029ac_tmp, item_ptr->ptr_8);
    GT_STORE_P(item_ptr->ptr_8 , ((void *) object_ptr) + (-1));
    if (object_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_001029ac_1, GT_LOAD_P(Vtable_001029ac_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      return;
    }
  }
  return;
}
