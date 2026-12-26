/* GT PSP EBOOT 0x001ac950 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001ac950(Arg0Object_eb20e3 *value)
{
  u32 result;
  if (((value->u8_fc == '\0') || (value->u8_f8 != '\0')) || (value->u8_f9 != '\0'))
  {
    result = FUN_73c9_001a7068(value);
    FUN_001ac8e4(value, result);
  }
  else
  {
    result = FUN_192f_001a65fc(value);
    FUN_001a7008(value, result);
  }
  FUN_001ac6b0(value);
  FUN_001ac0bc(value);
  return;
}
