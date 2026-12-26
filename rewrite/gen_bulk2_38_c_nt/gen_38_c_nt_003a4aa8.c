/* GT PSP EBOOT 0x003a4aa8 - leaf helper */
#include "gen_bulk2_38_c_nt.h"

void gen_38_c_nt_003a4aa8(GenObj_38_c_nt_arg0_4d3bb1 *object, u32 value2, u32 value3, float fvalue4)
{
  GenFrame_003a4aa8 frame;
  s32 offset;
  u32 result;
  GenObj_38_c_nt_003a4aa8_ptr *entry;
  entry = GT_LOAD_P(GenObj_38_c_nt_003a4aa8_ptr, object->f_1c);
  GT_STORE_P(object->f_0 , gen_tbl_004bd8e0);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      result = object->f_8;
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003a4aa8_1, GT_LOAD_P(GenVt_003a4aa8_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      result = object->f_8;
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003a4aa8_1, GT_LOAD_P(GenVt_003a4aa8_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
  }
  result = object->f_8;
  label_1:
  gen_callee_0038a5d8(result, object->f_c, frame.f_20);

  if (object->f_8 != 0)
  {
    gen_callee2_00331254(*((u32 *) (((void *) object) + 0x8)));
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bb518);
  return;
}
