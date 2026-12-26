/* GT PSP EBOOT 0x00202418 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00202418(Arg0Object_b42fca *value, s32 value2)
{
  if (value2 < 0)
  {
    return;
  }
  FUN_0040d1cc(&value->s32_a8, value->s32_a8 + (value2 * 0x60));
  return;
}
