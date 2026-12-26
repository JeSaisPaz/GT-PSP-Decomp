/* GT PSP EBOOT 0x000a6c74 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r2_sample_000a6c74(GenObj_r2_sample_arg0_49bf71 *object, GenObj_r2_sample_arg1_ea6f4a *object2, u32 value3)
{
  s32 offset;
  GenObj_r2_sample_000a6c74_ptr *entry;
  GenObj_r2_sample_000a6c74_ptr2 *entry2;
  GenObj_r2_sample_000a6c74_tmp2 *entry3;
  GenObj_r2_sample_000a6c74_ptr3 *entry4;
  GT_LOAD_P(GenObj_r2_sample_000a6c74_ptr2, object->f_0)->f_48 = value3;
  entry2 = GT_LOAD_P(GenObj_r2_sample_000a6c74_ptr2, object->f_0);
  entry2->f_0 = object2->f_0;
  entry3 = GT_LOAD_P(GenObj_r2_sample_000a6c74_tmp2, object2->f_4);
  entry4 = (void *) (&entry2->f_4);
  if (((void *) entry3) == GT_LOAD_P(GenObj_r2_sample_000a6c74_ptr3, entry2->f_4))
    goto label_1;
  if (entry3 != 0)
  {
    entry3->f_4 = entry3->f_4 + 1;
  }
  entry = (void *) GT_LOAD_P(GenObj_r2_sample_000a6c74_tmp2, entry4->f_0);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry4->f_0 , entry3);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000a6c74_1, GT_LOAD_P(GenVt_000a6c74_ptr, entry->f_0)->f_8)(entry, object2, gt_ptr_from_u32(value3));
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry4->f_0 , entry3);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000a6c74_1, GT_LOAD_P(GenVt_000a6c74_ptr, entry->f_0)->f_c)(entry, 0, 0);
  }
  GT_STORE_P(entry4->f_0 , entry3);
  label_1:
  entry4 = (void *) (&entry2->f_c);

  entry2->f_8 = object2->f_8;
  entry3 = GT_LOAD_P(GenObj_r2_sample_000a6c74_tmp2, object2->f_c);
  if (((void *) entry3) == GT_LOAD_P(GenObj_r2_sample_000a6c74_ptr3, entry2->f_c))
  {
    return;
  }
  if (entry3 == 0)
  {
    entry = (void *) GT_LOAD_P(GenObj_r2_sample_000a6c74_tmp2, entry4->f_0);
  }
  else
  {
    entry3->f_4 = entry3->f_4 + 1;
    entry = (void *) GT_LOAD_P(GenObj_r2_sample_000a6c74_tmp2, entry4->f_0);
  }
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry4->f_0 , entry3);
      return;
    }
    GT_LOAD_FN(GenVfn_000a6c74_1, GT_LOAD_P(GenVt_000a6c74_ptr, entry->f_0)->f_8)(entry, 0, 0);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry4->f_0 , entry3);
      return;
    }
    GT_LOAD_FN(GenVfn_000a6c74_1, GT_LOAD_P(GenVt_000a6c74_ptr, entry->f_0)->f_c)(entry, 0, 0);
  }
  GT_STORE_P(entry4->f_0 , entry3);
  return;
}
