/* GT PSP EBOOT 0x0028f9f4 - leaf helper */
#include "g2m_b10.h"
void *gen_g2m_b10_0028f9f4(Arg0Object_d6b033 *value, u32 value2)
{
  LocalView_g2m_b10_0028f9f4_ptr *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b10_0028f9f4_ptr, value->ptr_1c);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ae08c);
  }
  return GT_LOAD_FN(Vcall_0028f9f4_1, GT_LOAD_P(Vtable_0028f9f4_ptr, object_ptr->ptr_0)->ptr_dc)(object_ptr, value2);
}
