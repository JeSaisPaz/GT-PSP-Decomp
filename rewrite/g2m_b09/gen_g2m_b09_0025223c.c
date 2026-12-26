/* GT PSP EBOOT 0x0025223c - leaf helper */
#include "g2m_b09.h"
void gen_g2m_b09_0025223c(Arg0Object_d348ab *value, u32 value2)
{
  LocalView_g2m_b09_0025223c_ptr *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b09_0025223c_ptr, value->ptr_14);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ab798);
  }
  GT_LOAD_FN(Vcall_0025223c_1, GT_LOAD_P(Vtable_0025223c_ptr, object_ptr->ptr_0)->ptr_12c)(object_ptr, value, value2);
  return;
}
