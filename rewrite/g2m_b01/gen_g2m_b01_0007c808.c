/* GT PSP EBOOT 0x0007c808 - leaf helper */
#include "g2m_b01.h"
void gen_g2m_b01_0007c808(Arg0Object_16de73 *object, u32 value2, u32 value3)
{
  (void) value2;
  LocalView_g2m_b01_0007c808_ptr *object_ptr;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bd2a0);
  object_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0007c808_1, GT_LOAD_P(Vtable_0007c808_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_c, gt_ptr_from_u32(value3));
    object->u32_10 = 0;
    object->u32_c = 0;
  }
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bb428);
  FUN_00360654(object);
  return;
}
