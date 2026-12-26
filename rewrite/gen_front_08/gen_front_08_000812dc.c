/* GT PSP EBOOT 0x000812dc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000812dc(GenObj_front_08_arg0_f43a25 *value, s32 value2)
{
  GenObj_front_08_000812dc_tmp *entry;
  entry = GT_LOAD_P(GenObj_front_08_000812dc_tmp, value->f_c);
  if (value2 < 0)
  {
    entry->f_60_u32 = 0;
    entry->f_64 = entry->f_64 & 0xfffffffe;
    return;
  }
  entry->f_60 = value2;
  entry->f_64 = entry->f_64 | 1;
  return;
}
