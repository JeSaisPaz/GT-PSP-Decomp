/* GT PSP EBOOT 0x001b10e4 - leaf helper */
#include "p2_b06_00.h"
void fn_str_mparallelactor_001b10e4(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f0bc0, gen_str_004a1850, 0xa0, gen_code_001b0fd8, gen_code_001b17d8, gen_code_001b0ffc);
    return;
  }
  return;
}
