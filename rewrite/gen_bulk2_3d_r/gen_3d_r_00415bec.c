/* GT PSP EBOOT 0x00415bec - leaf helper */
#include "gen_bulk2_3d_r.h"

u32 gen_3d_r_00415bec(GenObj_3d_r_arg0_d8d5ae *value)
{
  u32 result;
  GenObj_3d_r_00415bec_ptr *entry;
  result = 0;
  entry = GT_LOAD_P(GenObj_3d_r_00415bec_ptr, value->f_14);
  if (entry != 0)
  {
    result = GT_LOAD_FN(GenVfn_00415bec_1, GT_LOAD_P(GenVt_00415bec_ptr, entry->f_0)->f_8)(entry);
  }
  return result;
}
