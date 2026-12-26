/* GT PSP EBOOT 0x001fb3e0 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fb3e0(Arg0Object_74ca12 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  LocalView_b07_proj_04_001fb3e0_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fb3e0_ptr, value->ptr_84);
  value->u8_98 = value2;
  for (; object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fb3e0_ptr, object_ptr->ptr_54))
  {
    GT_LOAD_FN(Vcall_001fb3e0_1, GT_LOAD_P(Vtable_001fb3e0_ptr, object_ptr->ptr_0)->ptr_1a8)(object_ptr, value->u8_98);
  }

  return;
}
