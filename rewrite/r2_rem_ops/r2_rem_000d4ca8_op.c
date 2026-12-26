/* GT PSP EBOOT 0x000d4ca8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d4ca8_op(GenObj_rem_arg0_4eae60 *value, GenObj_rem_arg1_21a06f *object2)
{
  s32 offset;
  GenObj_rem_000d4ca8_ptr *entry;
  GenObj_rem_000d4ca8_tmp2 *entry2;
  GenObj_rem_000d4ca8_ptr2 *entry3;
  value->f_678 = object2->f_0;
  entry2 = GT_LOAD_P(GenObj_rem_000d4ca8_tmp2, object2->f_4);
  entry3 = (void *) (&value->f_67c);
  if (((void *) entry2) != GT_LOAD_P(GenObj_rem_000d4ca8_ptr2, value->f_67c))
  {
    if (entry2 != 0)
    {
      entry2->f_4 = entry2->f_4 + 1;
    }
    entry = (void *) GT_LOAD_P(GenObj_rem_000d4ca8_tmp2, entry3->f_0);
    if (entry == 0)
    {
      label_1:
      GT_STORE_P(entry3->f_0_ptr1 , entry2);

    }
    else
    {
      offset = entry->f_4;
      entry->f_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_000d4ca8_1, GT_LOAD_P(GenVt_000d4ca8_ptr, entry->f_0)->f_8)(entry, object2);
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_000d4ca8_1, GT_LOAD_P(GenVt_000d4ca8_ptr, entry->f_0)->f_c)(entry, 0);
          goto label_1;
        }
        GT_STORE_P(entry3->f_0_ptr1 , entry2);
      }
      else
      {
        GT_STORE_P(entry3->f_0_ptr1 , entry2);
      }
    }
  }
  value->f_680 = object2->f_8;
  entry2 = GT_LOAD_P(GenObj_rem_000d4ca8_tmp2, object2->f_c);
  entry3 = (void *) (&value->f_684);
  if (((void *) entry2) != GT_LOAD_P(GenObj_rem_000d4ca8_ptr2, value->f_684))
  {
    if (entry2 != 0)
    {
      entry2->f_4 = entry2->f_4 + 1;
    }
    entry = (void *) GT_LOAD_P(GenObj_rem_000d4ca8_tmp2, entry3->f_0);
    if (entry == 0)
    {
      label_2:
      GT_STORE_P(entry3->f_0_ptr1 , entry2);

    }
    else
    {
      offset = entry->f_4;
      entry->f_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_000d4ca8_1, GT_LOAD_P(GenVt_000d4ca8_ptr, entry->f_0)->f_8)(entry, 0);
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_000d4ca8_1, GT_LOAD_P(GenVt_000d4ca8_ptr, entry->f_0)->f_c)(entry, 0);
          goto label_2;
        }
        GT_STORE_P(entry3->f_0_ptr1 , entry2);
      }
      else
      {
        GT_STORE_P(entry3->f_0_ptr1 , entry2);
      }
    }
  }
  value->f_688 = object2->f_10;
  entry2 = GT_LOAD_P(GenObj_rem_000d4ca8_tmp2, object2->f_14);
  entry3 = (void *) (&value->f_68c);
  if (((void *) entry2) != GT_LOAD_P(GenObj_rem_000d4ca8_ptr2, value->f_68c))
  {
    if (entry2 != 0)
    {
      entry2->f_4 = entry2->f_4 + 1;
    }
    entry = (void *) GT_LOAD_P(GenObj_rem_000d4ca8_tmp2, entry3->f_0);
    if (entry == 0)
    {
      label_3:
      GT_STORE_P(entry3->f_0_ptr1 , entry2);

    }
    else
    {
      offset = entry->f_4;
      entry->f_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_000d4ca8_1, GT_LOAD_P(GenVt_000d4ca8_ptr, entry->f_0)->f_8)(entry, 0);
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_000d4ca8_1, GT_LOAD_P(GenVt_000d4ca8_ptr, entry->f_0)->f_c)(entry, 0);
          goto label_3;
        }
        GT_STORE_P(entry3->f_0_ptr1 , entry2);
      }
      else
      {
        GT_STORE_P(entry3->f_0_ptr1 , entry2);
      }
    }
  }
  value->f_690 = object2->f_18;
  entry2 = GT_LOAD_P(GenObj_rem_000d4ca8_tmp2, object2->f_1c);
  entry3 = (void *) (&value->f_694);
  if (((void *) entry2) == GT_LOAD_P(GenObj_rem_000d4ca8_ptr2, value->f_694))
    goto label_4;
  if (entry2 != 0)
  {
    entry2->f_4 = entry2->f_4 + 1;
  }
  entry = (void *) GT_LOAD_P(GenObj_rem_000d4ca8_tmp2, entry3->f_0);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr1 , entry2);
      goto label_4;
    }
    GT_LOAD_FN(GenVfn_000d4ca8_1, GT_LOAD_P(GenVt_000d4ca8_ptr, entry->f_0)->f_8)(entry, 0);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr1 , entry2);
      goto label_4;
    }
    GT_LOAD_FN(GenVfn_000d4ca8_1, GT_LOAD_P(GenVt_000d4ca8_ptr, entry->f_0)->f_c)(entry, 0);
  }
  GT_STORE_P(entry3->f_0_ptr1 , entry2);
  label_4:
  gen_callee_785615_0038c024(((void *) value) + 0x698, ((void *) object2) + 0x20);

  return;
}
