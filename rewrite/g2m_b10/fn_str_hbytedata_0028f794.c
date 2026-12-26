/* GT PSP EBOOT 0x0028f794 - leaf helper */
#include "g2m_b10.h"
void *fn_str_hbytedata_0028f794(Arg0Object_65b139 *value, u32 value2, u32 value3, u32 value4)
{
  LocalView_g2m_b10_0028f794_ptr *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b10_0028f794_ptr, value->ptr_20);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ae0a0);
  }
  return GT_LOAD_FN(Vcall_0028f794_1, GT_LOAD_P(Vtable_0028f794_ptr, object_ptr->ptr_0)->ptr_e0)(object_ptr, value2, value3, value4);
}
