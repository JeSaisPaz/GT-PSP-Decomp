/* GT PSP EBOOT 0x000f633c - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f633c(Arg0Object_34bd02 *value)
{
  u32 word;
  word = 0;
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f633c_1, value->ptr_4) != 0)
  {
    word = (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f633c_1, value->ptr_4)->u32_0 & 0x1fff) >> 5;
  }
  return word;
}
