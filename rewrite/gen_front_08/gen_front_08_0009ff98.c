/* GT PSP EBOOT 0x0009ff98 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009ff98(GenObj_front_08_arg0_021d5b *value, u32 value2)
{
  s32 offset;
  offset = value->f_310;
  if (offset < 4)
  {
    *((u32 *) (((void *) (((void *) value) + (offset * 4))) + 0x300)) = value2;
    value->f_310 = offset + 1;
  }
  return;
}
