/* GT PSP EBOOT 0x003ab4a8 - leaf helper */
#include "gen_bulk2_38_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_38_retry_003ab4a8(GenObj_38_retry_arg0_d1b3c5 *object, u32 value2, u32 value3, float fvalue4)
{
  s32 offset;
  GenObj_38_retry_003ab4a8_ptr *entry;
  entry = GT_LOAD_P(GenObj_38_retry_003ab4a8_ptr, object->f_2c);
  GT_STORE_P(object->f_0 , gen_tbl_004befe0);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_retry_003ab4a8_ptr, object->f_24);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003ab4a8_1, GT_LOAD_P(GenVt_003ab4a8_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_retry_003ab4a8_ptr, object->f_24);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003ab4a8_1, GT_LOAD_P(GenVt_003ab4a8_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
  }
  entry = GT_LOAD_P(GenObj_38_retry_003ab4a8_ptr, object->f_24);
  label_1:
  if ((entry != 0) && ((offset = entry->f_8, entry->f_8 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003ab4a8_1, GT_LOAD_P(GenVt_003ab4a8_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
  }

  GT_STORE_P(object->f_0 , gen_tbl_004bf000);
  return;
}
