/* GT PSP EBOOT 0x003934f4 - leaf helper */
#include "g2m_b14.h"
void *gen_g2m_b14_003934f4(Arg0Object_2982ad *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_003934f4_1, GT_LOAD_P(Vtable_003934f4_object, object->ptr_0)->ptr_20)(gt_u32_from_ptr(object), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}
