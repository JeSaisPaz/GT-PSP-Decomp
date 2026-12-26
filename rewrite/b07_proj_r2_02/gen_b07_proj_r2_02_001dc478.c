/* GT PSP EBOOT 0x001dc478 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001dc478(Arg0Object_f6b745 *value)
{
  u32 result;
  u32 word;
  FUN_001b659c(value);
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_1a4)) + (-0xc)))) == 0)
  {
    return;
  }
  result = FUN_192f_001b94dc(value);
  word = value->u32_1b0;
  FUN_001a1614(result, &value->voidptr_1a4, (word & 0xf) >> 3, (word & 7) >> 2, (word & 3) >> 1);
  return;
}
