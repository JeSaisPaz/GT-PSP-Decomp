/* GT PSP EBOOT 0x001b6588 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b6588(Arg0Object_533db7 *value)
{
  value->u32_60 = (value->u32_60 & 0xfffffdff) | 0x100;
  return;
}
