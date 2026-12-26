/* GT PSP EBOOT 0x001c0b24 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c0b24(Arg0Object_dd3481 *value)
{
  s8 state;
  FUN_002f65e4(((void *) value) + 0x188, 0, 0);
  state = value->s8_151;
  if ((value->s8_150 == '\0') && (state == '\0'))
  {
    return;
  }
  FUN_00351aac(5, value->s8_150 == '\0');
  FUN_00351aac(6, state == '\0');
  return;
}
