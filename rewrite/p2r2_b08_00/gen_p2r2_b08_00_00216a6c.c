/* GT PSP EBOOT 0x00216a6c - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00216a6c(Arg0Object_dc7f24 *value)
{
  u32 word;
  FUN_003304e0(((void *) value) + 0x68);
  word = value->u32_64;
  FUN_0033057c(((void *) value) + 0x68);
  return word;
}
