/* GT PSP EBOOT 0x000a6ae8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000a6ae8_op(GenObj_rem_arg0_702a6e *object, GenObj_rem_arg1_149ee0 *object2)
{
  GenObj_rem_000a6ae8_tmp *entry;
  void *cursor;
  GenObj_rem_000a6ae8_ptr *entry2;
  GenObj_rem_000a6ae8_tmp3 *entry3;
  GenObj_rem_000a6ae8_ptr2 *entry4;
  entry = GT_LOAD_P(GenObj_rem_000a6ae8_tmp, object->f_0);
  entry->f_10 = object2->f_0;
  entry3 = GT_LOAD_P(GenObj_rem_000a6ae8_tmp3, object2->f_4);
  entry4 = (void *) (&entry->f_14);
  if (((void *) entry3) == GT_LOAD_P(GenObj_rem_000a6ae8_ptr2, entry->f_14))
    goto label_1;
  if (entry3 != 0)
  {
    entry3->f_4 = entry3->f_4 + 1;
  }
  entry2 = (void *) GT_LOAD_P(GenObj_rem_000a6ae8_tmp3, entry4->f_0);
  if (entry2 != 0)
  {
    cursor = GT_LOAD_P(GenObj_rem_000a6ae8_tmp, entry2->f_4);
    GT_STORE_P(entry2->f_4_ptr1 , cursor + (-1));
    if (cursor != ((void *) 1))
    {
      GT_STORE_P(entry4->f_0_ptr1 , entry3);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000a6ae8_1, GT_LOAD_P(GenVt_000a6ae8_ptr, entry2->f_0)->f_8)(entry2, object2);
    cursor = GT_LOAD_P(GenObj_rem_000a6ae8_tmp, entry2->f_8);
    GT_STORE_P(entry2->f_8_ptr1 , cursor + (-1));
    if (cursor != ((void *) 1))
    {
      GT_STORE_P(entry4->f_0_ptr1 , entry3);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000a6ae8_1, GT_LOAD_P(GenVt_000a6ae8_ptr, entry2->f_0)->f_c)(entry2, 0);
  }
  GT_STORE_P(entry4->f_0_ptr1 , entry3);
  label_1:
  entry->f_18 = object2->f_8;

  entry3 = GT_LOAD_P(GenObj_rem_000a6ae8_tmp3, object2->f_c);
  entry4 = (void *) (&entry->f_1c);
  if (((void *) entry3) == GT_LOAD_P(GenObj_rem_000a6ae8_ptr2, entry->f_1c))
  {
    return;
  }
  if (entry3 == 0)
  {
    entry2 = (void *) GT_LOAD_P(GenObj_rem_000a6ae8_tmp3, entry4->f_0);
  }
  else
  {
    entry3->f_4 = entry3->f_4 + 1;
    entry2 = (void *) GT_LOAD_P(GenObj_rem_000a6ae8_tmp3, entry4->f_0);
  }
  if (entry2 != 0)
  {
    entry = GT_LOAD_P(GenObj_rem_000a6ae8_tmp, entry2->f_4);
    GT_STORE_P(entry2->f_4_ptr1 , ((void *) entry) + (-1));
    if (entry != ((void *) 1))
    {
      GT_STORE_P(entry4->f_0_ptr1 , entry3);
      return;
    }
    GT_LOAD_FN(GenVfn_000a6ae8_1, GT_LOAD_P(GenVt_000a6ae8_ptr, entry2->f_0)->f_8)(entry2, 0);
    entry = GT_LOAD_P(GenObj_rem_000a6ae8_tmp, entry2->f_8);
    GT_STORE_P(entry2->f_8_ptr1 , ((void *) entry) + (-1));
    if (entry != ((void *) 1))
    {
      GT_STORE_P(entry4->f_0_ptr1 , entry3);
      return;
    }
    GT_LOAD_FN(GenVfn_000a6ae8_1, GT_LOAD_P(GenVt_000a6ae8_ptr, entry2->f_0)->f_c)(entry2, 0);
  }
  GT_STORE_P(entry4->f_0_ptr1 , entry3);
  return;
}
