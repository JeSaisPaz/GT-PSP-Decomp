/* GT PSP EBOOT 0x000f6374 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f6374(Arg0Object_d19228 *value)
{
  u32 word;
  word = 1;
  if ((GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6374_1, value->ptr_4) == 0) || ((GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6374_1, value->ptr_4)->u32_0 & 2) == 0))
  {
    word = 0;
  }
  return word;
}
