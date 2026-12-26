/* GT PSP EBOOT 0x00179580 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mserializable_00179580(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_00179534(gen_arru32_004f0080, gen_str_0049f2d8, gen_code_001796b8, gen_code_00179674);
    return;
  }
  return;
}
