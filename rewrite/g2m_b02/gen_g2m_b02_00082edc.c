/* GT PSP EBOOT 0x00082edc - leaf helper */
#include "g2m_b02.h"
void *gen_g2m_b02_00082edc(Arg0Object_2111a3 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_00082edc_1, GT_LOAD_P(Vtable_00082edc_obj1, ((LocalView_g2m_b02_00082edc_obj1 *) GT_LOAD_P(void, value->voidptr_4))->ptr_0)->ptr_18)(gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4))), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}
