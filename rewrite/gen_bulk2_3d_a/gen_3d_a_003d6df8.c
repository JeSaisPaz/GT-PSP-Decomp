/* GT PSP EBOOT 0x003d6df8 - leaf helper */
#include "gen_bulk2_3d_a.h"

u32 gen_3d_a_003d6df8(GenObj_3d_a_arg0_3b3146 *value)
{
  u32 result;
  GenObj_3d_a_003d6df8_ptr *entry;
  result = 0;
  entry = GT_LOAD_P(GenObj_3d_a_003d6df8_ptr, value->f_14);
  if (entry != 0)
  {
    result = GT_LOAD_FN(GenVfn_003d6df8_1, GT_LOAD_P(GenVt_003d6df8_ptr, entry->f_0)->f_8)(entry);
  }
  return result;
}
