/* GT PSP EBOOT 0x000f6efc - leaf helper */
#include "p2r6_b03_00.h"
#include "../include/gt_fpu.h"
float p2r6_p2r6_b03_00_000f6efc(Arg0Object_f547fc *object, s32 value2)
{
  float value_f;
  if (GT_LOAD_P(LocalView_p2r6_b03_00_NestedView_000f6efc_1, object->ptr_4) != 0)
  {
    return gt_fpu_from_bits(*((u32 *) (((value2 * 0x10) + GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r6_b03_00_NestedView_000f6efc_1, object->ptr_4)->voidptr_50)) + 0xc)));
  }
  value_f = GenBitsF32((u32) 0);
  if (GT_LOAD_P(LocalView_p2r6_b03_00_NestedView_000f6efc_2, object->ptr_0) != 0)
  {
    value_f = gt_fpu_from_bits(*((u32 *) (((value2 * 0x10) + GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r6_b03_00_NestedView_000f6efc_2, object->ptr_0)->voidptr_5c)) + 0xc)));
  }
  return value_f;
}
