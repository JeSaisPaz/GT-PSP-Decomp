/* GT PSP EBOOT 0x000f6ed4 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f6ed4(Arg0Object_060b1a *object)
{
  u32 word;
  word = 0;
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6ed4_1, object->ptr_4) != 0)
  {
    return GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6ed4_1, object->ptr_4)->u32_4c;
  }
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6ed4_2, object->ptr_0) != 0)
  {
    word = (u32) GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6ed4_2, object->ptr_0)->u16_3a;
  }
  return word;
}
