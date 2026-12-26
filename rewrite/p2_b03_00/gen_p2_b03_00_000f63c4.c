/* GT PSP EBOOT 0x000f63c4 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f63c4(Arg0Object_f95983 *value)
{
  u32 word;
  word = 1;
  if ((GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f63c4_1, value->ptr_4) == 0) || ((GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f63c4_1, value->ptr_4)->u32_0 & 8) == 0))
  {
    word = 0;
  }
  return word;
}
