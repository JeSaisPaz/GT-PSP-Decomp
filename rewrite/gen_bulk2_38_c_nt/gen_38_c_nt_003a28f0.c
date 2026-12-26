/* GT PSP EBOOT 0x003a28f0 - leaf helper */
#include "gen_bulk2_38_c_nt.h"

void gen_38_c_nt_003a28f0(GenObj_38_c_nt_arg0_fc3b15 *value, GenObj_38_c_nt_arg1_9eb8af *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  s32 offset;
  u32 word;
  GenObj_38_c_nt_003a28f0_ptr *entry;
  GenObj_38_c_nt_003a28f0_ptr2 *entry2;
  GenObj_38_c_nt_003a28f0_ptr3 *entry3;
  entry = GT_LOAD_P(GenObj_38_c_nt_003a28f0_ptr, object2->f_4);
  word = object2->f_0;
  value = ((void *) value) + ((s32) ((1 - ((u32) value->f_25)) * 8));
  if (entry != 0)
  {
    entry->f_4 = entry->f_4 + 1;
  }
  value->f_14 = word;
  entry3 = (void *) (&value->f_18);
  if (((void *) entry) == GT_LOAD_P(GenObj_38_c_nt_003a28f0_ptr3, value->f_18))
    goto label_1;
  if (entry == 0)
  {
    entry2 = (void *) GT_LOAD_P(GenObj_38_c_nt_003a28f0_ptr, entry3->f_0);
  }
  else
  {
    entry->f_4 = entry->f_4 + 1;
    entry2 = (void *) GT_LOAD_P(GenObj_38_c_nt_003a28f0_ptr, entry3->f_0);
  }
  if (entry2 != 0)
  {
    offset = entry2->f_4;
    entry2->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0 , entry);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003a28f0_1, GT_LOAD_P(GenVt_003a28f0_ptr2, entry2->f_0)->f_8)(entry2, 0, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
    offset = entry2->f_8;
    entry2->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0 , entry);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003a28f0_1, GT_LOAD_P(GenVt_003a28f0_ptr2, entry2->f_0)->f_c)(entry2, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
  }
  GT_STORE_P(entry3->f_0 , entry);
  label_1:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003a28f0_1, GT_LOAD_P(GenVt_003a28f0_ptr, entry->f_0)->f_8)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003a28f0_1, GT_LOAD_P(GenVt_003a28f0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      return;
    }
  }

  return;
}
