/* GT PSP EBOOT 0x001bd72c - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bd72c(Arg0Object_fc02c3 *value, u32 value2)
{
  value->u32_78 = value2;
  FUN_70f2_0016635c(value2, ((void *) value) + 0x80, ((void *) value) + 0x84, ((void *) value) + 0x88, ((void *) value) + 0x8c);
  return;
}
