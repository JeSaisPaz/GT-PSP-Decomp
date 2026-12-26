/* GT PSP EBOOT 0x004161b8 - leaf helper */
#include "gen_bulk2_3d_s.h"

u32 gen_3d_s_004161b8(GenObj_3d_s_arg0_ab3921 *value)
{
  u32 result;
  GenObj_3d_s_004161b8_ptr *entry;
  entry = GT_LOAD_P(GenObj_3d_s_004161b8_ptr, value->f_14);
  if (entry == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(GenVfn_004161b8_1, GT_LOAD_P(GenVt_004161b8_ptr, entry->f_0)->f_8)(entry);
  return result;
}
