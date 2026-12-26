/* GT PSP EBOOT 0x000964f0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000964f0(GenObj_front_08_arg0_49e650 *value)
{
  s32 offset;
  GenObj_front_08_000964f0_ptr *entry;
  entry = GT_LOAD_P(GenObj_front_08_000964f0_ptr, value->f_4);
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_000964f0_1, GT_LOAD_P(GenVt_000964f0_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_000964f0_1, GT_LOAD_P(GenVt_000964f0_ptr, entry->f_0)->f_c)(entry);
      return;
    }
  }
  return;
}
