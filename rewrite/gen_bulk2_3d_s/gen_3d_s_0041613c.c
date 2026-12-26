/* GT PSP EBOOT 0x0041613c - leaf helper */
#include "gen_bulk2_3d_s.h"

float gen_3d_s_0041613c(GenObj_3d_s_arg0_4e6aaa *value)
{
  GenObj_3d_s_0041613c_ptr *entry;
  float fvalue;
  entry = GT_LOAD_P(GenObj_3d_s_0041613c_ptr, value->f_14);
  if (entry == 0)
  {
    return 0;
  }
  fvalue = GT_LOAD_FN(GenVfn_0041613c_1, GT_LOAD_P(GenVt_0041613c_ptr, entry->f_0)->f_8)(entry);
  return fvalue;
}
