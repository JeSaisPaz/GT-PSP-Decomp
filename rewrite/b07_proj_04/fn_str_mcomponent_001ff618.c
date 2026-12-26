/* GT PSP EBOOT 0x001ff618 - leaf helper */
#include "b07_proj_04.h"
void fn_str_mcomponent_001ff618(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0306_0028e114(gen_arru32_004f1d5c, gen_str_004a4c9c, 0x120, gen_code_001ff570, gen_code_001ffa6c, gen_code_001ff594);
    return;
  }
  return;
}
