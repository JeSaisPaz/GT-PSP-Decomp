/* GT PSP EBOOT 0x002bbc28 - leaf helper */
#include "g3_missing.h"
void *gen_g3_missing_002bbc28(Arg0Object_c6fe54 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  return GT_LOAD_FN(Vcall_002bbc28_1, GT_LOAD_P(Vtable_002bbc28_object, object->ptr_0)->ptr_10)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}
