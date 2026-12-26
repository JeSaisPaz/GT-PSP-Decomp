/* GT PSP EBOOT 0x000d4f8c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d4f8c_op(GenObj_rem_arg0_853f07 *value, GenObj_rem_arg1_d7bd62 *value2)
{
  GenFrame_000d4f8c frame;
  s32 offset;
  GenObj_rem_000d4f8c_ptr *entry;
  GenObj_rem_000d4f8c_tmp2 *entry2;
  GenObj_rem_000d4f8c_ptr2 *entry3;
  if (((void *) (&value->f_65c)) == value2)
  {
    return;
  }
  frame.f_2c = value->f_65c;
  frame.f_28 = value->f_660;
  frame.f_24 = value->f_664;
  value->f_65c_u32 = 0;
  value->f_660 = 0;
  value->f_664 = 0;
  gen_callee_01936d_0038be44(frame.f_2c, frame.f_28, frame.f_30);
  if (frame.f_2c != 0)
  {
    gen_callee_9c76c8_00331254(frame.f_2c);
  }
  gen_callee_fb9809_0038c024(&value->f_65c, value2);
  value->f_668 = value2->f_c;
  entry2 = GT_LOAD_P(GenObj_rem_000d4f8c_tmp2, value2->f_10);
  entry3 = (void *) (&value->f_66c);
  if (((void *) entry2) == GT_LOAD_P(GenObj_rem_000d4f8c_ptr2, value->f_66c))
    goto label_1;
  if (entry2 != 0)
  {
    entry2->f_4 = entry2->f_4 + 1;
  }
  entry = (void *) GT_LOAD_P(GenObj_rem_000d4f8c_tmp2, entry3->f_0);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr1 , entry2);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000d4f8c_1, GT_LOAD_P(GenVt_000d4f8c_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr1 , entry2);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000d4f8c_1, GT_LOAD_P(GenVt_000d4f8c_ptr, entry->f_0)->f_c)(entry);
  }
  GT_STORE_P(entry3->f_0_ptr1 , entry2);
  label_1:
  value->f_670 = value2->f_14;

  entry2 = GT_LOAD_P(GenObj_rem_000d4f8c_tmp2, value2->f_18);
  entry3 = (void *) (&value->f_674);
  if (((void *) entry2) == GT_LOAD_P(GenObj_rem_000d4f8c_ptr2, value->f_674))
  {
    return;
  }
  if (entry2 == 0)
  {
    entry = (void *) GT_LOAD_P(GenObj_rem_000d4f8c_tmp2, entry3->f_0);
  }
  else
  {
    entry2->f_4 = entry2->f_4 + 1;
    entry = (void *) GT_LOAD_P(GenObj_rem_000d4f8c_tmp2, entry3->f_0);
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
    GT_LOAD_FN(GenVfn_000d4f8c_1, GT_LOAD_P(GenVt_000d4f8c_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry3->f_0_ptr1 , entry2);
      return;
    }
    GT_LOAD_FN(GenVfn_000d4f8c_1, GT_LOAD_P(GenVt_000d4f8c_ptr, entry->f_0)->f_c)(entry);
  }
  GT_STORE_P(entry3->f_0_ptr1 , entry2);
  return;
}
