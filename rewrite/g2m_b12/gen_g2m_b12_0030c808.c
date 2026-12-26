/* GT PSP EBOOT 0x0030c808 - leaf helper */
#include "g2m_b12.h"
u32 gen_g2m_b12_0030c808(Arg0Object_5ed72d *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) value2;
  (void) value3;
  return GT_LOAD_FN(Vcall_0030c808_1, GT_LOAD_P(Vtable_0030c808_object, object->ptr_0)->ptr_44)(object, GT_LOAD_P(LocalView_g2m_b12_NestedView_0030c808_1, object->ptr_50)->u32_0, gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0))), gt_ptr_from_u32(value4), value5, value6, fvalue7, fvalue8, fvalue9, fvalue10);
}
