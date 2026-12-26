/* GT PSP EBOOT 0x004160f0 - leaf helper */
#include "gen_bulk2_3d_s.h"

void gen_3d_s_004160f0(GenObj_3d_s_arg0_0f9806 *value, u32 value2)
{
  GenObj_3d_s_004160f0_ptr *entry;
  entry = GT_LOAD_P(GenObj_3d_s_004160f0_ptr, value->f_14);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_004160f0_1, GT_LOAD_P(GenVt_004160f0_ptr, entry->f_0)->f_c)(entry, gt_ptr_from_u32(value2));
  return;
}
