/* GT PSP EBOOT 0x002dfc84 - leaf helper */
#include "p2r6_b11_00.h"
void p2r6_p2r6_b11_00_002dfc84(Arg0Object_d8d68c *value, u32 value2, u32 value3)
{
  if (value2 < 0x28)
  {
    if (((s32) value2) < 0x20)
    {
      fn_sgxsnd_002daa5c(value2, value3);
    }
    else
    {
      *((u32 *) (((value2 * 4) + GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r6_b11_00_NestedView_002dfc84_1, value->ptr_10)->voidptr_10)) + 0x30)) = value3;
    }
  }
  return;
}
