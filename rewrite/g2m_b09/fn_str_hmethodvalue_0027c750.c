/* GT PSP EBOOT 0x0027c750 - leaf helper */
#include "g2m_b09.h"
void *fn_str_hmethodvalue_0027c750(Arg0Object_b08046 *value, u32 value2, u32 value3, u32 value4)
{
  LocalView_g2m_b09_0027c750_ptr *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b09_0027c750_ptr, value->ptr_18);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ad524);
  }
  return GT_LOAD_FN(Vcall_0027c750_1, GT_LOAD_P(Vtable_0027c750_ptr, object_ptr->ptr_0)->ptr_34)(object_ptr, value2, ((void *) value) + 0x14, value3, value4);
}
