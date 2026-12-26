/* GT PSP EBOOT 0x002dfcd8 - leaf helper */
#include "p2r6_b11_00.h"
u32 p2r6_p2r6_b11_00_002dfcd8(Arg0Object_ac457e *value, u32 value2)
{
  u32 result;
  result = 0;
  if (value2 < 0x28)
  {
    if (((s32) value2) < 0x20)
    {
      result = fn_sgxsnd_002daacc(value2);
    }
    else
    {
      result = *((u32 *) (((value2 * 4) + GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r6_b11_00_NestedView_002dfcd8_1, value->ptr_10)->voidptr_10)) + 0x30));
    }
  }
  return result;
}
