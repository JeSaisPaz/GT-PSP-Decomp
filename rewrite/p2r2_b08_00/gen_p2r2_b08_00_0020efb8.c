/* GT PSP EBOOT 0x0020efb8 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_0020efb8(Arg0Object_3ce97f *value)
{
  u8 word;
  FUN_00330888(((void *) value) + 0x10);
  word = value->u8_1f5;
  FUN_00330b24(((void *) value) + 0x10);
  return (u8) (word);
}
