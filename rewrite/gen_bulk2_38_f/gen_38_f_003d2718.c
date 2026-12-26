/* GT PSP EBOOT 0x003d2718 - leaf helper */
#include "gen_bulk2_38_f.h"

void gen_38_f_003d2718(GenObj_38_f_arg0_e8e294 *object, u32 value2, u32 value3, float fvalue4)
{
  s32 offset;
  GenObj_38_f_003d2718_ptr *entry;
  entry = GT_LOAD_P(GenObj_38_f_003d2718_ptr, object->f_14);
  GT_STORE_P(object->f_0 , gen_tbl_004c15e0);
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003d2718_1, GT_LOAD_P(GenVt_003d2718_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003d2718_1, GT_LOAD_P(GenVt_003d2718_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
    }
  }
  gen_callee_003aaf88(object);
  return;
}
