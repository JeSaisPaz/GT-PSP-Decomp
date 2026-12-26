/* GT PSP EBOOT 0x00382db8 - leaf helper */
#include "g2m_b14.h"
void *gen_g2m_b14_00382db8(Arg0Object_4a135d *value)
{
  LocalView_g2m_b14_00382db8_ptr *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b14_00382db8_ptr, value->ptr_14);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_00493dc4);
  }
  return GT_LOAD_FN(Vcall_00382db8_1, GT_LOAD_P(Vtable_00382db8_ptr, object_ptr->ptr_0)->ptr_ec)(object_ptr);
}
