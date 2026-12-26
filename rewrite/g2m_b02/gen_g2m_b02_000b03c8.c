/* GT PSP EBOOT 0x000b03c8 - leaf helper */
#include "g2m_b02.h"
float gen_g2m_b02_000b03c8(Arg0Object_173972 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) value3;
  (void) value4;
  return GT_LOAD_FN(Vcall_000b03c8_1, GT_LOAD_P(Vtable_000b03c8_obj1, ((LocalView_g2m_b02_000b03c8_obj1 *) GT_LOAD_P(void, value->voidptr_38))->ptr_0)->ptr_1c)(GT_LOAD_P(void, value->voidptr_38), ((void *) value) + 4, value2, value, gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}
