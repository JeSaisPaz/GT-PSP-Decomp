/* GT PSP EBOOT 0x001fa534 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fa534(Arg1Object_811089 *value, Arg1Object_811089 *value2)
{
  u8 word;
  FUN_002090cc(value, value2);
  if (value2 != 0)
  {
    word = value2->u8_124;
    value->u32_128 = value2->u32_128;
    value->u8_124 = word;
  }
  return;
}
