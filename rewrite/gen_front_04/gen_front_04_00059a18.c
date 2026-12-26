/* GT PSP EBOOT 0x00059a18 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00059a18(GenObj_front_04_arg0_8649c6 *value)
{
  GenObj_front_04_00059a18_tmp *entry;
  GenObj_front_04_00059a18_tmp2 *entry2;
  s32 offset;
  offset = 0;
  entry = (void *) value;
  entry2 = (void *) value;
  do
  {
    offset = offset + 1;
    if ((entry->f_40 != '\0') && (entry2->f_44 != (-1)))
    {
      entry2->f_44_u32 = 0xffffffff;
      entry->f_40_u8 = 0;
    }
    entry = ((void *) entry) + 1;
    entry2 = ((void *) entry2) + 4;
  }
  while (offset != 2);
  entry = 0;
  do
  {
    entry = ((void *) entry) + 1;
    value->f_118 = 0xffffffff;
    value = ((void *) value) + 4;
  }
  while (entry != ((void *) 2));
  return;
}
