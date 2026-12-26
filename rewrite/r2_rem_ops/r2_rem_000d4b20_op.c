/* GT PSP EBOOT 0x000d4b20 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d4b20_op(GenObj_rem_arg0_564e00 *value, GenObj_rem_arg1_dfeba2 *object2)
{
  s32 offset;
  GenObj_rem_000d4b20_ptr *entry;
  GenObj_rem_000d4b20_tmp2 *entry2;
  GenObj_rem_000d4b20_ptr2 *entry3;
  entry3 = (void *) (&value->f_6a8);
  value->f_6a4 = object2->f_0;
  entry2 = GT_LOAD_P(GenObj_rem_000d4b20_tmp2, object2->f_4);
  if (((void *) entry2) == GT_LOAD_P(GenObj_rem_000d4b20_ptr2, value->f_6a8))
    goto label_1;
  if (entry2 != 0)
  {
    entry2->f_4 = entry2->f_4 + 1;
  }
  entry = (void *) GT_LOAD_P(GenObj_rem_000d4b20_tmp2, entry3->f_0);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr1 , entry2);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000d4b20_1, GT_LOAD_P(GenVt_000d4b20_ptr, entry->f_0)->f_8)(entry, object2);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr1 , entry2);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000d4b20_1, GT_LOAD_P(GenVt_000d4b20_ptr, entry->f_0)->f_c)(entry, 0);
  }
  GT_STORE_P(entry3->f_0_ptr1 , entry2);
  label_1:
  value->f_6ac = object2->f_8;

  entry2 = GT_LOAD_P(GenObj_rem_000d4b20_tmp2, object2->f_c);
  entry3 = (void *) (&value->f_6b0);
  if (((void *) entry2) == GT_LOAD_P(GenObj_rem_000d4b20_ptr2, value->f_6b0))
  {
    return;
  }
  if (entry2 == 0)
  {
    entry = (void *) GT_LOAD_P(GenObj_rem_000d4b20_tmp2, entry3->f_0);
  }
  else
  {
    entry2->f_4 = entry2->f_4 + 1;
    entry = (void *) GT_LOAD_P(GenObj_rem_000d4b20_tmp2, entry3->f_0);
  }
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr1 , entry2);
      return;
    }
    GT_LOAD_FN(GenVfn_000d4b20_1, GT_LOAD_P(GenVt_000d4b20_ptr, entry->f_0)->f_8)(entry, 0);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr1 , entry2);
      return;
    }
    GT_LOAD_FN(GenVfn_000d4b20_1, GT_LOAD_P(GenVt_000d4b20_ptr, entry->f_0)->f_c)(entry, 0);
  }
  GT_STORE_P(entry3->f_0_ptr1 , entry2);
  return;
}
