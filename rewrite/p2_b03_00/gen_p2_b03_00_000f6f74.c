/* GT PSP EBOOT 0x000f6f74 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f6f74(Arg0Object_aa9b29 *object)
{
  u32 word;
  word = 0;
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6f74_1, object->ptr_4) != 0)
  {
    return GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6f74_1, object->ptr_4)->u32_ac;
  }
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6f74_2, object->ptr_0) != 0)
  {
    word = (u32) GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6f74_2, object->ptr_0)->u16_52;
  }
  return word;
}
