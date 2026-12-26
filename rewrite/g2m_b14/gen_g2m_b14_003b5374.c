/* GT PSP EBOOT 0x003b5374 - leaf helper */
#include "g2m_b14.h"
void gen_g2m_b14_003b5374(Arg0Object_ec7601 *object, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
  LocalView_g2m_b14_003b5374_ptr *object_ptr;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bfbf8);
  object_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_003b5374_1, GT_LOAD_P(Vtable_003b5374_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_8, gt_ptr_from_u32(value3), fvalue4);
    object->u32_8 = 0;
    object->u32_c = 0;
  }
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bb518);
  return;
}
