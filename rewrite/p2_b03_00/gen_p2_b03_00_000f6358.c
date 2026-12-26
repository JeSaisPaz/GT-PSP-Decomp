/* GT PSP EBOOT 0x000f6358 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f6358(Arg0Object_afe8e8 *value)
{
  u32 word;
  word = 0;
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6358_1, value->ptr_4) != 0)
  {
    word = (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6358_1, value->ptr_4)->u32_0 & 0x1fffff) >> 0xd;
  }
  return word;
}
