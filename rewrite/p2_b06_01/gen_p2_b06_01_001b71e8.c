/* GT PSP EBOOT 0x001b71e8 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b71e8(Arg0Object_aff838 *value)
{
  s32 state;
  value->u32_60 = (value->u32_60 & 0xfffffeff) | 0x200;
  state = FUN_001b6f28(value);
  if (state == 0)
  {
    return;
  }
  FUN_001b6f40(value, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_58)) + 4));
  return;
}
