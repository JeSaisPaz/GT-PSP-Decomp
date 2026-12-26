/* GT PSP EBOOT 0x000976b0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000976b0(GenObj_front_08_arg0_375ea4 *object, GenObj_front_08_arg1_e005ea *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  u32 word;
  s32 offset;
  GenObj_front_08_000976b0_ptr *entry;
  GenObj_front_08_000976b0_ptr2 *entry2;
  GenObj_front_08_000976b0_ptr3 *entry3;
  entry = GT_LOAD_P(GenObj_front_08_000976b0_ptr, object->f_4);
  word = object->f_0;
  if (entry != 0)
  {
    entry->f_4 = entry->f_4 + 1;
  }
  object2->f_0 = word;
  entry3 = (void *) (&object2->f_4);
  if (((void *) entry) == ((void *) GT_LOAD_P(GenObj_front_08_000976b0_ptr3, object2->f_4)))
    goto label_1;
  if (entry == 0)
  {
    entry2 = (void *) GT_LOAD_P(GenObj_front_08_000976b0_ptr, entry3->f_0);
  }
  else
  {
    entry->f_4 = entry->f_4 + 1;
    entry2 = (void *) GT_LOAD_P(GenObj_front_08_000976b0_ptr, entry3->f_0);
  }
  if (entry2 != 0)
  {
    offset = entry2->f_4;
    entry2->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr1 , entry);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000976b0_1, GT_LOAD_P(GenVt_000976b0_ptr2, entry2->f_0)->f_8)(entry2, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
    offset = entry2->f_8;
    entry2->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr1 , entry);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000976b0_1, GT_LOAD_P(GenVt_000976b0_ptr2, entry2->f_0)->f_c)(entry2, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
  }
  GT_STORE_P(entry3->f_0_ptr1 , entry);
  label_1:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_000976b0_1, GT_LOAD_P(GenVt_000976b0_ptr, entry->f_0)->f_8)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_000976b0_1, GT_LOAD_P(GenVt_000976b0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      return;
    }
  }

  return;
}
