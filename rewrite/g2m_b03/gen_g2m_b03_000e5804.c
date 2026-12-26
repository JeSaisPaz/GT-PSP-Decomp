/* GT PSP EBOOT 0x000e5804 - leaf helper */
#include "g2m_b03.h"
void gen_g2m_b03_000e5804(u32 value, u32 value2, Arg2Object_971b25 *value3, float fvalue4)
{
  LocalView_g2m_b03_000e5804_ptr *object_ptr;
  if ((value3 == 0) || ((object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b03_000e5804_ptr, value3->ptr_134), object_ptr == 0)))
  {
    return;
  }
  GT_LOAD_FN(Vcall_000e5804_1, GT_LOAD_P(Vtable_000e5804_ptr, object_ptr->ptr_0)->ptr_8c)(object_ptr, value, value2, fvalue4);
  return;
}
