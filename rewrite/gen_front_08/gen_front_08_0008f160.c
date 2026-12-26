/* GT PSP EBOOT 0x0008f160 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008f160(GenObj_front_08_arg0_b0071b *value)
{
  s32 offset;
  value->f_844c = 0;
  offset = 4;
  value->f_30 = 0;
  value->f_34 = 0;
  value->f_8448 = 0;
  do
  {
    offset = offset + (-1);
    value->f_41c = 0;
    value = ((void *) value) + 0x3e8;
  }
  while (offset != 0);
  return;
}
