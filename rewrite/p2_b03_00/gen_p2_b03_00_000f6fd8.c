/* GT PSP EBOOT 0x000f6fd8 - leaf helper */
#include "p2_b03_00.h"
#include "../include/gt_fpu.h"
float gen_p2_b03_00_000f6fd8(Arg0Object_7dcf41 *object)
{
  float value_f;
  value_f = GenBitsF32((u32) 0);
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6fd8_1, object->ptr_4) != 0)
  {
    return gt_fpu_from_bits(GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6fd8_1, object->ptr_4)->u32_18);
  }
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6fd8_2, object->ptr_0) != 0)
  {
    value_f = GenBitsF32((u32) GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6fd8_2, object->ptr_0)->u32_18);
  }
  return value_f;
}
