/* GT PSP EBOOT 0x0011864c - leaf helper */
#include "g2m_b04.h"
void *gen_g2m_b04_0011864c(Arg0Object_47298e *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_0011864c_1, GT_LOAD_P(Vtable_0011864c_obj1, ((LocalView_g2m_b04_0011864c_obj1 *) GT_LOAD_P(void, value->voidptr_1fc))->ptr_0)->ptr_14)(((LocalView_g2m_b04_0011864c_obj1 *) GT_LOAD_P(void, value->voidptr_1fc)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}
