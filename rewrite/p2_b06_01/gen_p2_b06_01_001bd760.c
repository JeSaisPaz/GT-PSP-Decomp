/* GT PSP EBOOT 0x001bd760 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001bd760(Arg0Object_a7b59c *value)
{
  if ((value->u32_60 & 0x200) != 0)
  {
    value->u32_78 = 0;
  }
  return FUN_0020c5b8(value);
}
