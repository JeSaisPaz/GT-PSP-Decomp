/* GT PSP EBOOT 0x0020f990 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_0020f990(Arg0Object_70341d *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  FUN_00330888(((void *) value) + 0x10);
  value->u8_782 = value2;
  FUN_002c92ec(((void *) value) + 0x240, value2);
  return FUN_00330b24(((void *) value) + 0x10);
}
