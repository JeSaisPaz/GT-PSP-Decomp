/* GT PSP EBOOT 0x00076c44 - leaf helper */
#include "g2m_b01.h"
void gen_g2m_b01_00076c44(Arg0Object_a3ac15 *object, u32 value2, u32 value3)
{
  (void) value2;
  LocalView_g2m_b01_00076c44_ptr *object_ptr;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bbda8);
  object_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_00076c44_1, GT_LOAD_P(Vtable_00076c44_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_4, gt_ptr_from_u32(value3));
    object->u32_8 = 0;
    object->u32_4 = 0;
  }
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bbde8);
  FUN_00360654(object);
  return;
}
