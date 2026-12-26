/* GT PSP EBOOT 0x000d6fec - leaf helper */
#include "g2m_b03.h"
void gen_g2m_b03_000d6fec(u32 value, Arg1Object_43b23e *value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  (void) value3;
  LocalView_g2m_b03_000d6fec_ptr *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b03_000d6fec_ptr, value2->ptr_134);
  if (object_ptr == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_000d6fec_1, GT_LOAD_P(Vtable_000d6fec_ptr, object_ptr->ptr_0)->ptr_58)(object_ptr, ((void *) value2) + 4, value, value4, value5, fvalue6, fvalue7, value8, fvalue9, fvalue10);
  return;
}
