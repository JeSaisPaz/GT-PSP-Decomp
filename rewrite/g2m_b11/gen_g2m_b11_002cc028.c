/* GT PSP EBOOT 0x002cc028 - leaf helper */
#include "g2m_b11.h"
u32 gen_g2m_b11_002cc028(Arg0Object_d48d0e *object, u32 value2, u32 value3, u32 value4, float fvalue5, float fvalue6, u32 value7, u32 value8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_002cc028_1, GT_LOAD_P(Vtable_002cc028_object, object->ptr_0)->ptr_4c)(object, gt_ptr_from_u32(value2), value3, value4, fvalue5, fvalue6, value7, value8, fvalue9, fvalue10);
}
