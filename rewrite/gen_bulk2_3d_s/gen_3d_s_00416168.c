/* GT PSP EBOOT 0x00416168 - leaf helper */
#include "gen_bulk2_3d_s.h"

void gen_3d_s_00416168(GenObj_3d_s_arg0_5224f8 *value, float fvalue2)
{
  GenObj_3d_s_00416168_ptr *entry;
  entry = GT_LOAD_P(GenObj_3d_s_00416168_ptr, value->f_14);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00416168_1, GT_LOAD_P(GenVt_00416168_ptr, entry->f_0)->f_c)(entry, fvalue2);
  return;
}
