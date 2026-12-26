/* GT PSP EBOOT 0x000f2160 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f2160(Arg0Object_d2e672 *value, u32 value2, u32 value3)
{
  FUN_000f20dc(value);
  value->u32_c = value2;
  value->u8_14 = 0;
  value->u32_10 = value3 / 0x10c;
  FUN_000f1bd8(value);
  return;
}
