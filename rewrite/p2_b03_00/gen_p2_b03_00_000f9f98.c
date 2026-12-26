/* GT PSP EBOOT 0x000f9f98 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f9f98(Arg0Object_e295ef *value)
{
  if (value->s32_4 != 0)
  {
    FUN_5ca4_00331254(value->s32_4);
    value->u32_4 = 0;
  }
  return;
}
