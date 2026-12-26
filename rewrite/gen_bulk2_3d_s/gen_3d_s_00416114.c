/* GT PSP EBOOT 0x00416114 - leaf helper */
#include "gen_bulk2_3d_s.h"

void gen_3d_s_00416114(GenObj_3d_s_arg0_bb97aa *value, u8 value2)
{
  GenObj_3d_s_00416114_ptr *entry;
  entry = GT_LOAD_P(GenObj_3d_s_00416114_ptr, value->f_14);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00416114_1, GT_LOAD_P(GenVt_00416114_ptr, entry->f_0)->f_c)(entry, value2);
  return;
}
