/* GT PSP EBOOT 0x0015d67c - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r3_rows_0015d67c(GenObj_r3_rows_arg0_21ab98 *object, GenObj_r3_rows_arg1_155843 *object2)
{
  s32 offset;
  GenObj_r3_rows_0015d67c_ptr *entry;
  GenObj_r3_rows_0015d67c_tmp2 *entry2;
  GenObj_r3_rows_0015d67c_ptr2 *entry3;
  entry3 = (void *) (&object->f_10);
  gen_callee_003304e0(((void *) object) + 0x18);
  object->f_c = object2->f_0;
  entry2 = GT_LOAD_P(GenObj_r3_rows_0015d67c_tmp2, object2->f_4);
  if (((void *) entry2) == GT_LOAD_P(GenObj_r3_rows_0015d67c_ptr2, object->f_10))
  {
    entry2 = (void *) GT_LOAD_P(GenVt_0015d67c_object, object->f_0);
    goto label_1;
  }
  if (entry2 != 0)
  {
    entry2->f_4 = entry2->f_4 + 1;
  }
  entry = (void *) GT_LOAD_P(GenObj_r3_rows_0015d67c_tmp2, entry3->f_0);
  if (entry == 0)
  {
    label_2:
    GT_STORE_P(entry3->f_0 , entry2);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0015d67c_1, GT_LOAD_P(GenVt_0015d67c_ptr, entry->f_0)->f_8)(entry);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_0015d67c_1, GT_LOAD_P(GenVt_0015d67c_ptr, entry->f_0)->f_c)(entry);
        goto label_2;
      }
      GT_STORE_P(entry3->f_0 , entry2);
    }
    else
    {
      GT_STORE_P(entry3->f_0 , entry2);
    }
  }
  entry2 = (void *) GT_LOAD_P(GenVt_0015d67c_object, object->f_0);
  label_1:
  GT_LOAD_FN(GenVfn_0015d67c_1, GT_LOAD_P(GenVt_0015d67c_object, object->f_0)->f_c)(object);

  return gen_callee_0033057c(((void *) object) + 0x18);
}
