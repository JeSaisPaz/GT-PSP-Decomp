/* GT PSP EBOOT 0x0009d384 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009d384(GenObj_front_08_arg0_fb1325 *value, u32 value2)
{
  s32 offset;
  s32 offset2;
  if (0 < value->f_14)
  {
    offset2 = 0;
    offset = 0;
    do
    {
      offset2 = offset2 + 1;
      gen_callee_5c902f_0009ff98(value->f_8 + offset, value2);
      offset = offset + 0x430;
    }
    while (offset2 < value->f_14);
  }
  return;
}
