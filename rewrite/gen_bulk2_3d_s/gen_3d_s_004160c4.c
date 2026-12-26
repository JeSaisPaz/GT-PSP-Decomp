/* GT PSP EBOOT 0x004160c4 - leaf helper */
#include "gen_bulk2_3d_s.h"

u32 gen_3d_s_004160c4(GenObj_3d_s_arg0_f488a0 *value)
{
  u32 result;
  GenObj_3d_s_004160c4_ptr *entry;
  entry = GT_LOAD_P(GenObj_3d_s_004160c4_ptr, value->f_14);
  if (entry == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(GenVfn_004160c4_1, GT_LOAD_P(GenVt_004160c4_ptr, entry->f_0)->f_8)(entry);
  return result;
}
