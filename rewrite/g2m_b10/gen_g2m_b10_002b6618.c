/* GT PSP EBOOT 0x002b6618 - leaf helper */
#include "g2m_b10.h"
void *gen_g2m_b10_002b6618(float fvalue, Arg1Object_48af49 *object2, u32 value3, u32 value4, u32 value5, u8 value6, u32 value7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) fvalue8;
  return GT_LOAD_FN(Vcall_002b6618_1, GT_LOAD_P(Vtable_002b6618_object2, object2->ptr_0)->ptr_30)(0.0f, fvalue, object2, value3, value4, value5, value6, gt_ptr_from_u32(value7), fvalue9, fvalue10);
}
