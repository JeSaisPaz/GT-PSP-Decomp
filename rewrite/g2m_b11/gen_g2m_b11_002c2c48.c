/* GT PSP EBOOT 0x002c2c48 - leaf helper */
#include "g2m_b11.h"
void *gen_g2m_b11_002c2c48(float fvalue, float fvalue2, Arg2Object_96bed2 *object3, u32 value4, u8 value5, u32 value6, u32 value7, u32 value8, float fvalue9, float fvalue10)
{
  (void) fvalue9;
  (void) value6;
  return GT_LOAD_FN(Vcall_002c2c48_1, GT_LOAD_P(Vtable_002c2c48_object3, object3->ptr_0)->ptr_2c)(fvalue, fvalue2, 0.0f, object3, value4, value5, 0, gt_ptr_from_u32(value7), value8, fvalue10);
}
