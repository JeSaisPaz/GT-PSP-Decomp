/* GT PSP EBOOT 0x00283430 - leaf helper */
#include "g2m_b10.h"
void *fn_str_hfunctionvalue_00283430(Arg0Object_40f9f2 *value, u32 value2, u32 value3, u32 value4)
{
  LocalView_g2m_b10_00283430_ptr *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b10_00283430_ptr, value->ptr_14);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ad90c);
  }
  return GT_LOAD_FN(Vcall_00283430_1, GT_LOAD_P(Vtable_00283430_ptr, object_ptr->ptr_0)->ptr_38)(object_ptr, value2, value3, value4);
}
