/* GT PSP EBOOT 0x00059b04 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00059b04(GenObj_front_04_arg0_8640d4 *value)
{
  GenObj_front_04_00059b04_tmp *entry;
  s32 offset;
  value->f_17 = 1;
  offset = 0;
  value->f_24 = 0xffffffff;
  value->f_16 = 1;
  value->f_15 = 0;
  value->f_1c = 0xffffffff;
  value->f_20 = 0xffffffff;
  entry = (void *) value;
  do
  {
    offset = offset + 1;
    value->f_40 = 0;
    value = ((void *) value) + 1;
    entry->f_44 = 0xffffffff;
    entry = ((void *) entry) + 4;
  }
  while (offset != 2);
  return;
}
