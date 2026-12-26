/* GT PSP EBOOT 0x000f1b6c - leaf helper */
#include "p2_b03_00.h"
void fn_str_fireworks_glare_psp_000f1b6c(Arg0Object_c9345f *value, s32 value2)
{
  u32 result;
  value->u32_1c = 0xffffffff;
  value->s32_18 = value2;
  if (value2 != 0)
  {
    result = FUN_002f2ea8(value2, gen_str_0049cc3c);
    value->u32_1c = result;
  }
  return;
}
