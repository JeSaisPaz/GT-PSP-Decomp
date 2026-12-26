/* GT PSP EBOOT 0x00276eb0 - leaf helper */
#include "g2m_b09.h"
void *gen_g2m_b09_00276eb0(Arg0Object_acf7e1 *value, u32 value2)
{
  LocalView_g2m_b09_00276eb0_ptr *object_ptr;
  FUN_0025950c(&value->ptr_1c);
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b09_00276eb0_ptr, value->ptr_1c);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ad23c);
  }
  return GT_LOAD_FN(Vcall_00276eb0_1, GT_LOAD_P(Vtable_00276eb0_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, value2, ((void *) value) + 0x18);
}
