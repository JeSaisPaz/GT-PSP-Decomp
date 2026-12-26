/* GT PSP EBOOT 0x0006ffa4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006ffa4(GenObj_front_06_arg0_729b67 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  s32 offset;
  GenObj_front_06_0006ffa4_ptr *entry;
  entry = GT_LOAD_P(GenObj_front_06_0006ffa4_ptr, value->f_18);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_front_06_0006ffa4_ptr, value->f_10);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0006ffa4_1, GT_LOAD_P(GenVt_0006ffa4_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_front_06_0006ffa4_ptr, value->f_10);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0006ffa4_1, GT_LOAD_P(GenVt_0006ffa4_ptr, entry->f_0)->f_c)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
  }
  entry = GT_LOAD_P(GenObj_front_06_0006ffa4_ptr, value->f_10);
  label_1:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_0006ffa4_1, GT_LOAD_P(GenVt_0006ffa4_ptr, entry->f_0)->f_8)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0006ffa4_1, GT_LOAD_P(GenVt_0006ffa4_ptr, entry->f_0)->f_c)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      return;
    }
  }

  return;
}
