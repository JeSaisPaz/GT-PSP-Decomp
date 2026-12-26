/* GT PSP EBOOT 0x00440570 - leaf helper */
#include "g2m_b17.h"
u32 gen_g2m_b17_00440570(Arg0Object_fadb24 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) value2;
  (void) value3;
  (void) value4;
  (void) value5;
  return GT_LOAD_FN(Vcall_00440570_1, GT_LOAD_P(Vtable_00440570_object, object->ptr_0)->ptr_48)(gt_u32_from_ptr(object), 0, 0, 0, 0, value6, fvalue7, fvalue8, fvalue9, fvalue10);
}
