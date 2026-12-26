/* GT PSP EBOOT 0x001f127c - leaf helper */
#include "g2m_b07.h"
void gen_g2m_b07_001f127c(u32 value, Arg1Object_972a4d *object2)
{
  (void) value;
  GT_LOAD_FN(Vcall_001f127c_1, GT_LOAD_P(Vtable_001f127c_object2, object2->ptr_0)->ptr_17c)(object2, gt_u32_from_ptr(object2));
  return;
}
