/* GT PSP EBOOT 0x003140f4 - leaf helper */
#include "p2_b12_00.h"
void *gen_p2_b12_00_003140f4(Arg0Object_668b0e *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) value2;
  GT_LOAD_FN(Vcall_003140f4_1, GT_LOAD_P(Vtable_003140f4_object, object->ptr_0)->ptr_1c)(object, 0, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  FUN_00320d84(object, ((u32 *) object)[(object->s32_1874 * 2) + 0x619], ((u32 *) object)[(object->s32_1874 * 2) + 0x61a]);
  object->s32_1874 = object->s32_1874 ^ 1;
  return GT_LOAD_FN(Vcall_003140f4_2, GT_LOAD_P(Vtable_003140f4_object, object->ptr_0)->ptr_18)(object);
}
