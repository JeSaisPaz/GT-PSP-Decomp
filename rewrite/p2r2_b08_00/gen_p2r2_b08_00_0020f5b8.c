/* GT PSP EBOOT 0x0020f5b8 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_0020f5b8(Arg0Object_12c315 *value)
{
  u32 word;
  FUN_00330888(((void *) value) + 0x10);
  word = value->u32_1c0;
  FUN_00330b24(((void *) value) + 0x10);
  return word;
}
