/* GT PSP EBOOT 0x00179674 - leaf helper */
#include "g2m_b05.h"
void gen_g2m_b05_00179674(void)
{
  LocalView_g2m_b05_00179674_tmp *object_ptr;
  object_ptr = (void *) FUN_003ea9bc();
  FUN_70d5_003e5b60(object_ptr, object_ptr->u32_8);
  GT_STORE_P(object_ptr->ptr_10 , (void *) (((void *) object_ptr) + 4));
  object_ptr->u32_14 = 0;
  GT_STORE_P(object_ptr->ptr_c , (void *) (((void *) object_ptr) + 4));
  object_ptr->u32_8 = 0;
  return;
}
