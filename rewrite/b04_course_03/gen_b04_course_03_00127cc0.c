/* GT PSP EBOOT 0x00127cc0 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00127cc0(Arg0Object_a363f9 *value)
{
  LocalView_b04_course_03_00127cc0_ptr *object_ptr;
  LocalView_b04_course_03_00127cc0_ptr2 *item_ptr;
  s32 *aux_ptr;
  FUN_0031e694(value);
  object_ptr = GT_LOAD_P(LocalView_b04_course_03_00127cc0_ptr, value->ptr_260);
  aux_ptr = ((void *) object_ptr) + 4;
  item_ptr = GT_LOAD_P(LocalView_b04_course_03_00127cc0_ptr2, object_ptr->ptr_0);
  if (item_ptr == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_00127cc0_1, GT_LOAD_P(Vtable_00127cc0_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr, 1, value->u32_60, aux_ptr);
  FUN_001277e8((void *) (((u8 *) GT_LOAD_P(LocalView_b04_course_03_00127cc0_ptr, value->ptr_260)) + 0x78), aux_ptr, aux_ptr);
  FUN_00127410((void *) (((u8 *) GT_LOAD_P(LocalView_b04_course_03_00127cc0_ptr, value->ptr_260)) + 0x90), object_ptr->s32_3c);
  return;
}
