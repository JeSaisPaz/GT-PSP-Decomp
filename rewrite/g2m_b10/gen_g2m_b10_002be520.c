/* GT PSP EBOOT 0x002be520 - leaf helper */
#include "g2m_b10.h"
void *gen_g2m_b10_002be520(float fvalue, Arg1Object_d60665 *object2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) value4;
  return GT_LOAD_FN(Vcall_002be520_1, GT_LOAD_P(Vtable_002be520_object2, object2->ptr_0)->ptr_1c)(object2, value3, gt_fpu_trunc_w(GenMulF(fvalue, 65536.0f)), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), gt_ptr_from_u32(value7), 0.0f, fvalue8, fvalue9, fvalue10);
}
