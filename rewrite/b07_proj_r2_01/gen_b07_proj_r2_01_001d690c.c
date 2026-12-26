/* GT PSP EBOOT 0x001d690c - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d690c(Arg0Object_a11cdd *value, Arg1Object_9d3597 *value2)
{
  if ((((void *) value) + 0x170) != value2)
  {
    FUN_1eba_001601c4(((void *) value) + 0x170, value2);
    value->u32_180 = value2->u32_10;
  }
  return;
}
