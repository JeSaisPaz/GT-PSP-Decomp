/* GT PSP EBOOT 0x002529c4 - leaf helper */
#include "g2m_b09.h"
void gen_g2m_b09_002529c4(Arg0Object_956cd1 *value, u32 value2)
{
  LocalView_g2m_b09_002529c4_ptr *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b09_002529c4_ptr, value->ptr_14);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ab798);
  }
  GT_LOAD_FN(Vcall_002529c4_1, GT_LOAD_P(Vtable_002529c4_ptr, object_ptr->ptr_0)->ptr_150)(object_ptr, value, value2);
  return;
}
