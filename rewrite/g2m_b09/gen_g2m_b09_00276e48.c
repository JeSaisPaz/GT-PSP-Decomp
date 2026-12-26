/* GT PSP EBOOT 0x00276e48 - leaf helper */
#include "g2m_b09.h"
void *gen_g2m_b09_00276e48(Arg0Object_3096b8 *value, u32 value2)
{
  LocalView_g2m_b09_00276e48_ptr *object_ptr;
  FUN_0025950c(&value->ptr_1c);
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b09_00276e48_ptr, value->ptr_1c);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ad23c);
  }
  return GT_LOAD_FN(Vcall_00276e48_1, GT_LOAD_P(Vtable_00276e48_ptr, object_ptr->ptr_0)->ptr_20)(object_ptr, ((void *) value) + 0x18, value2);
}
