/* GT PSP EBOOT 0x0043b0a0 - leaf helper */
#include "g2m_b16.h"
void gen_g2m_b16_0043b0a0(Arg0Object_a3ac15 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9)
{
  (void) value2;
  LocalView_g2m_b16_0043b0a0_ptr *object_ptr;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d3000);
  object_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0043b0a0_1, GT_LOAD_P(Vtable_0043b0a0_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_4, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, value6, fvalue7, fvalue8, fvalue9);
    object->u32_8 = 0;
    object->u32_4 = 0;
  }
  FUN_002ee0e8(object);
  FUN_00360654(object);
  return;
}
