/* GT PSP EBOOT 0x000f7000 - leaf helper */
#include "p2_b03_00.h"
#include "../include/gt_fpu.h"
float gen_p2_b03_00_000f7000(Arg0Object_bd51f5 *object)
{
  float value_f;
  value_f = GenBitsF32((u32) 0);
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f7000_1, object->ptr_4) != 0)
  {
    return gt_fpu_from_bits(GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f7000_1, object->ptr_4)->u32_1c);
  }
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f7000_2, object->ptr_0) != 0)
  {
    value_f = GenBitsF32((u32) GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f7000_2, object->ptr_0)->u32_1c);
  }
  return value_f;
}
