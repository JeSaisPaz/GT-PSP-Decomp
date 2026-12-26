/* GT PSP EBOOT 0x00058ba4 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00058ba4(GenObj_front_04_arg0_f298de *object)
{
  GenObj_front_04_00058ba4_tmp *entry;
  entry = GT_LOAD_P(GenObj_front_04_00058ba4_tmp, object->f_0);
  if ((entry->f_17 == '\0') && (entry->f_16 == '\0'))
  {
    entry->f_15 = 1;
  }
  return;
}
