/* GT PSP EBOOT 0x001d7588 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d7588(Arg0Object_95caeb *value, Arg1Object_9d3597 *value2)
{
  if ((((void *) value) + 0x190) != value2)
  {
    FUN_1eba_001601c4(((void *) value) + 0x190, value2);
    value->u32_1a0 = value2->u32_10;
  }
  return;
}
