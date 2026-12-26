/* GT PSP EBOOT 0x00396958 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

GenObj_38_b_nt_arg0_190a0e *gen_38_b_nt_00396958(GenObj_38_b_nt_arg0_190a0e *object, GenObj_38_b_nt_arg1_3c3b90 *object2)
{
  GenFrame_00396958 frame;
  s32 offset;
  GenObj_38_b_nt_00396958_ptr *entry;
  GenObj_38_b_nt_00396958_tmp2 *entry2;
  GenObj_38_b_nt_00396958_ptr2 *entry3;
  if (((void *) object) == object2)
  {
    return object;
  }
  frame.f_2c = object->f_0;
  frame.f_28 = object->f_4;
  frame.f_24 = object->f_8;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  gen_callee_0038be44(frame.f_2c, frame.f_28, frame.f_30);
  if (frame.f_2c != 0)
  {
    gen_callee_00331254(frame.f_2c);
  }
  gen_callee_0038c024(object, object2);
  object->f_c = object2->f_c;
  entry2 = GT_LOAD_P(GenObj_38_b_nt_00396958_tmp2, object2->f_10);
  entry3 = (void *) (&object->f_10);
  if (((void *) entry2) == GT_LOAD_P(GenObj_38_b_nt_00396958_ptr2, object->f_10))
    goto label_1;
  if (entry2 != 0)
  {
    entry2->f_4 = entry2->f_4 + 1;
  }
  entry = (void *) GT_LOAD_P(GenObj_38_b_nt_00396958_tmp2, entry3->f_0);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0 , entry2);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_00396958_1, GT_LOAD_P(GenVt_00396958_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0 , entry2);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_00396958_1, GT_LOAD_P(GenVt_00396958_ptr, entry->f_0)->f_c)(entry);
  }
  GT_STORE_P(entry3->f_0 , entry2);
  label_1:
  object->f_14 = object2->f_14;

  entry2 = GT_LOAD_P(GenObj_38_b_nt_00396958_tmp2, object2->f_18);
  entry3 = (void *) (&object->f_18);
  if (((void *) entry2) == GT_LOAD_P(GenObj_38_b_nt_00396958_ptr2, object->f_18))
  {
    return object;
  }
  if (entry2 == 0)
  {
    entry = (void *) GT_LOAD_P(GenObj_38_b_nt_00396958_tmp2, entry3->f_0);
  }
  else
  {
    entry2->f_4 = entry2->f_4 + 1;
    entry = (void *) GT_LOAD_P(GenObj_38_b_nt_00396958_tmp2, entry3->f_0);
  }
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0 , entry2);
      return object;
    }
    GT_LOAD_FN(GenVfn_00396958_1, GT_LOAD_P(GenVt_00396958_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0 , entry2);
      return object;
    }
    GT_LOAD_FN(GenVfn_00396958_1, GT_LOAD_P(GenVt_00396958_ptr, entry->f_0)->f_c)(entry);
  }
  GT_STORE_P(entry3->f_0 , entry2);
  return object;
}
