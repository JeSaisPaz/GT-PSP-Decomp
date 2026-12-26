/* GT PSP EBOOT 0x000eb8fc - leaf helper */
#include "g2m_b03.h"
void *gen_g2m_b03_000eb8fc(Arg0Object_846b87 *object, s32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  object->s32_c0 = value2;
  return GT_LOAD_FN(Vcall_000eb8fc_1, GT_LOAD_P(Vtable_000eb8fc_object, object->ptr_0)->ptr_10)(object, ((void *) object) + 0xbc, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}
