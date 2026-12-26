/* GT PSP EBOOT 0x000f63ec - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f63ec(Arg0Object_dfd34c *value)
{
  u32 word;
  word = 1;
  if ((GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f63ec_1, value->ptr_4) == 0) || ((GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f63ec_1, value->ptr_4)->u32_0 & 0x10) == 0))
  {
    word = 0;
  }
  return word;
}
