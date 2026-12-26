/* GT PSP EBOOT 0x001f5170 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f5170(Arg0Object_b42fca *value, s32 value2)
{
  if (value2 < 0)
  {
    return;
  }
  FUN_00408a90(&value->s32_a8, value->s32_a8 + (value2 * 0x40));
  return;
}
