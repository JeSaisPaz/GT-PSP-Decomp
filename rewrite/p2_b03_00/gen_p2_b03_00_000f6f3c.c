/* GT PSP EBOOT 0x000f6f3c - leaf helper */
#include "p2_b03_00.h"
s32 gen_p2_b03_00_000f6f3c(Arg0Object_0720fa *object, s32 value2)
{
  s32 word;
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6f3c_1, object->ptr_4) != 0)
  {
    return GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6f3c_1, object->ptr_4)->s32_50 + (value2 * 0x10);
  }
  word = 0;
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6f3c_2, object->ptr_0) != 0)
  {
    word = GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f6f3c_2, object->ptr_0)->s32_5c + (value2 * 0x10);
  }
  return word;
}
