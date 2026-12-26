/* GT PSP EBOOT 0x003ad758 - leaf helper */
#include "g2m_b14.h"
float gen_g2m_b14_003ad758(Arg0Object_c0d78d *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) value2;
  return GT_LOAD_FN(Vcall_003ad758_1, GT_LOAD_P(Vtable_003ad758_object, object->ptr_0)->ptr_20)(object, 0, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}
