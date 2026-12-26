/* GT PSP EBOOT 0x000f639c - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f639c(Arg0Object_7071bf *value)
{
  u32 word;
  word = 1;
  if ((GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f639c_1, value->ptr_4) == 0) || ((GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f639c_1, value->ptr_4)->u32_0 & 4) == 0))
  {
    word = 0;
  }
  return word;
}
