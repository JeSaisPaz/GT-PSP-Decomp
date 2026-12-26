/* GT PSP EBOOT 0x0015d4d8 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_0015d4d8(GenObj_r3_rows_arg0_ee04fa *object)
{
  s32 offset;
  GenObj_r3_rows_0015d4d8_ptr *entry;
  GenObj_r3_rows_0015d4d8_ptr2 *entry2;
  GenObj_r3_rows_0015d4d8_tmp2 *entry3;
  if (((s8) object->f_14) == '\0')
  {
    return;
  }
  gen_callee_003304e0(((void *) object) + 0x18);
  entry3 = (void *) GT_LOAD_P(GenObj_r3_rows_0015d4d8_ptr2, object->f_10);
  object->f_4 = object->f_c;
  entry2 = (void *) (&object->f_8);
  if (((void *) entry3) == GT_LOAD_P(GenObj_r3_rows_0015d4d8_ptr2, object->f_8))
    goto label_1;
  if (entry3 != 0)
  {
    entry3->f_4 = entry3->f_4 + 1;
  }
  entry = (GenObj_r3_rows_0015d4d8_ptr *) GT_LOAD_P(GenVt_0015d4d8_ptr2, entry2->f_0);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry2->f_0 , (void *) entry3);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0015d4d8_1, GT_LOAD_P(GenVt_0015d4d8_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry2->f_0 , (void *) entry3);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0015d4d8_1, GT_LOAD_P(GenVt_0015d4d8_ptr, entry->f_0)->f_c)(entry);
  }
  GT_STORE_P(entry2->f_0 , (void *) entry3);
  label_1:
  object->f_14_u8 = 0;

  entry3 = GT_LOAD_FN(GenVfn_0015d4d8_2, GT_LOAD_P(GenVt_0015d4d8_object, object->f_0)->f_8)(object);
  if (entry3 == 0)
  {
    entry2 = GT_LOAD_P(GenObj_r3_rows_0015d4d8_ptr2, object->f_10);
    object->f_c = 0;
    GT_STORE_P(object->f_10 , 0);
    if ((entry2 != 0) && ((entry3 = GT_LOAD_P(GenObj_r3_rows_0015d4d8_tmp2, entry2->f_4), GT_STORE_P(entry2->f_4 , ((void *) entry3) + (-1)), entry3 == ((void *) 1))))
    {
      GT_LOAD_FN(GenVfn_0015d4d8_1, GT_LOAD_P(GenVt_0015d4d8_ptr2, entry2->f_0)->f_8)(entry2);
      entry3 = GT_LOAD_P(GenObj_r3_rows_0015d4d8_tmp2, entry2->f_8);
      GT_STORE_P(entry2->f_8 , ((void *) entry3) + (-1));
      if (entry3 == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_0015d4d8_1, GT_LOAD_P(GenVt_0015d4d8_ptr2, entry2->f_0)->f_c)(entry2);
      }
    }
  }
  gen_callee_0033057c(((void *) object) + 0x18);
  return;
}
