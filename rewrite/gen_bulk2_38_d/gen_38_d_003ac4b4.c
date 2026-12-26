/* GT PSP EBOOT 0x003ac4b4 - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003ac4b4(GenObj_38_d_arg0_b18cc9 *object, u32 value2, u32 value3, float fvalue4)
{
  s32 offset;
  GenObj_38_d_003ac4b4_ptr *entry;
  entry = GT_LOAD_P(GenObj_38_d_003ac4b4_ptr, object->f_14);
  GT_STORE_P(object->f_0 , gen_tbl_004bef90);
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003ac4b4_1, GT_LOAD_P(GenVt_003ac4b4_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003ac4b4_1, GT_LOAD_P(GenVt_003ac4b4_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
    }
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bb488);
  return;
}
