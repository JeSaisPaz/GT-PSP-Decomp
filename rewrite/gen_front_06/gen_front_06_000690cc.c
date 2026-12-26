/* GT PSP EBOOT 0x000690cc - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000690cc(GenObj_front_06_arg0_12123b *object)
{
  GenObj_front_06_000690cc_ptr *entry;
  s32 offset;
  GenObj_front_06_000690cc_ptr2 *entry2;
  GenObj_front_06_000690cc_ptr3 *entry3;
  offset = 4;
  GT_STORE_P(object->f_0 , gen_tbl_004bb748);
  gen_callee_7c5c8d_00067f44(object, 0);
  do
  {
    offset = offset + (-1);
    gen_callee_4daa64_00067600();
  }
  while (offset != 0);
  entry3 = GT_LOAD_P(GenObj_front_06_000690cc_ptr3, object->f_4);
  offset = 0;
  if (entry3 == 0)
    goto label_1;
  entry2 = (void *) entry3;
  do
  {
    entry = (void *) GT_LOAD_P(void, entry2->f_1c_ptr);
    offset = offset + 1;
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_000690cc_1, GT_LOAD_P(GenVt_000690cc_ptr, entry->f_0)->f_2c)(entry);
      entry2->f_1c = 0;
    }
    entry2 = ((void *) entry2) + 4;
  }
  while (offset != 3);
  gen_callee_53d556_00391120(((void *) entry3) + 0x1f4, entry3->f_1fc);
  gen_callee_1caf2c_0038fd3c(((void *) entry3) + 0x1dc, entry3->f_1e4);
  gen_callee_20804a_00391080(((void *) entry3) + 0x1c4, entry3->f_1cc);
  entry = GT_LOAD_P(GenObj_front_06_000690cc_ptr, entry3->f_13c);
  GT_STORE_P(entry3->f_f8 , gen_tbl_004c2850);
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_000690cc_1, GT_LOAD_P(GenVt_000690cc_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_000690cc_1, GT_LOAD_P(GenVt_000690cc_ptr, entry->f_0)->f_c)(entry);
    }
  }
  GT_STORE_P(entry3->f_f8 , gen_tbl_004c2838);
  gen_callee_ad8094_00324dc4(((void *) entry3) + 0x110);
  entry = GT_LOAD_P(GenObj_front_06_000690cc_ptr, entry3->f_108);
  if (entry == 0)
  {
    label_2:
    entry = GT_LOAD_P(GenObj_front_06_000690cc_ptr, entry3->f_100);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_000690cc_1, GT_LOAD_P(GenVt_000690cc_ptr, entry->f_0)->f_8)(entry);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_000690cc_1, GT_LOAD_P(GenVt_000690cc_ptr, entry->f_0)->f_c)(entry);
        goto label_2;
      }
      entry = GT_LOAD_P(GenObj_front_06_000690cc_ptr, entry3->f_100);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_front_06_000690cc_ptr, entry3->f_100);
    }
  }
  if (entry == 0)
  {
    label_3:
    entry = GT_LOAD_P(GenObj_front_06_000690cc_ptr, entry3->f_f4);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_000690cc_1, GT_LOAD_P(GenVt_000690cc_ptr, entry->f_0)->f_8)(entry);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_000690cc_1, GT_LOAD_P(GenVt_000690cc_ptr, entry->f_0)->f_c)(entry);
        goto label_3;
      }
      entry = GT_LOAD_P(GenObj_front_06_000690cc_ptr, entry3->f_f4);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_front_06_000690cc_ptr, entry3->f_f4);
    }
  }
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_000690cc_1, GT_LOAD_P(GenVt_000690cc_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_000690cc_1, GT_LOAD_P(GenVt_000690cc_ptr, entry->f_0)->f_c)(entry);
    }
  }
  gen_callee_cfb022_000794ec(((void *) entry3) + 0x88);
  gen_callee_a94680_00106fc0(((void *) entry3) + 96);
  GT_STORE_P(entry3->f_38 , gen_tbl_004bbf08);
  gen_callee_ffc3d0_000788e8(((void *) entry3) + 60);
  GT_STORE_P(entry3->f_38 , gen_tbl_004d3118);
  GT_STORE_P(entry3->f_0 , gen_tbl_004bb758);
  gen_callee_20377e_0031bd74(entry3);
  gen_callee_b738e8_00360654(entry3);
  label_1:
  gen_callee_afd10b_00360654(object);

  return;
}
