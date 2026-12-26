/* GT PSP EBOOT 0x0020a9e0 - leaf helper */
#include "p2_b08_00.h"
void fn_str_madjustment_0020a9e0(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f2100, gen_str_004a5588, 0x20, gen_code_0020a858, gen_code_0020b030, gen_code_0020a87c);
    return;
  }
  return;
}
