/* GT PSP EBOOT 0x002035e4 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_002035e4(Arg0Object_be0517 *value)
{
  value->u32_1a0 = (value->u32_1a0 & 0xfffffff7) | (((u32) (value->f32_13c == 1.0f)) << 3);
  return;
}
