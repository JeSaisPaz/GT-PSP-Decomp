/* GT PSP EBOOT 0x0020f71c - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0020f71c(Arg0Object_c11341 *value)
{
  FUN_00330888(((void *) value) + 0x10);
  if (value->s32_c == 1)
  {
    value->u8_40 = 1;
  }
  else
    if (value->s32_c == 2)
  {
    FUN_00324c74(((void *) value) + 0x200);
  }
  FUN_00330b24(((void *) value) + 0x10);
  return;
}
