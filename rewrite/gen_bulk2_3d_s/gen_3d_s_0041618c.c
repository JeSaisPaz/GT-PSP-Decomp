/* GT PSP EBOOT 0x0041618c - leaf helper */
#include "gen_bulk2_3d_s.h"

u32 gen_3d_s_0041618c(GenObj_3d_s_arg0_33ec5c *value)
{
  u32 result;
  GenObj_3d_s_0041618c_ptr *entry;
  entry = GT_LOAD_P(GenObj_3d_s_0041618c_ptr, value->f_14);
  if (entry == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(GenVfn_0041618c_1, GT_LOAD_P(GenVt_0041618c_ptr, entry->f_0)->f_8)(entry);
  return result;
}
