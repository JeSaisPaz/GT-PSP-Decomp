/* GT PSP EBOOT 0x0015d928 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_0015d928(GenObj_r3_rows_arg0_85c3a0 *object, u32 value2, s32 value3, s32 value4, GenObj_r3_rows_arg4_bd3481 *object5, s32 value6, GenObj_r3_rows_arg6_76e1d3 *object7)
{
  GenFrame_0015d928 frame;
  GenObj_r3_rows_0015d928_ptr *entry;
  GenObj_r3_rows_0015d928_ptr2 *entry2;
  s32 *handle;
  GenObj_r3_rows_0015d928_ptr4 *entry3;
  s32 offset;
  GenObj_r3_rows_0015d928_tmp2 *entry4;
  GenObj_r3_rows_0015d928_ptr5 *entry5;
  entry5 = GT_LOAD_P(GenObj_r3_rows_0015d928_ptr5, object7->f_4);
  entry4 = GT_LOAD_P(GenObj_r3_rows_0015d928_tmp2, object7->f_0);
  if (entry5 != 0)
  {
    GT_STORE_P(entry5->f_4 , ((void *) GT_LOAD_P(GenObj_r3_rows_0015d928_tmp2, entry5->f_4)) + 1);
  }
  entry = gen_callee_0035e344(0x6c);
  gen_callee_002bc640(entry);
  GT_STORE_P(entry->f_30 , (void *) gen_func_003de7c4);
  GT_STORE_P(entry->f_0 , (void *) gen_tbl_004c28d0);
  GT_STORE_P(entry->f_38 , entry4);
  entry->f_20 = 0;
  entry->f_24 = 0;
  entry->f_28 = 0;
  entry->f_2c = 0;
  entry->f_34 = 0;
  GT_STORE_P(entry->f_3c , entry5);
  if (entry5 != 0)
  {
    GT_STORE_P(entry5->f_4 , ((void *) GT_LOAD_P(GenObj_r3_rows_0015d928_tmp2, entry5->f_4)) + 1);
  }
  entry->f_40 = object->f_0;
  entry4 = GT_LOAD_P(GenObj_r3_rows_0015d928_tmp2, object->f_4);
  GT_STORE_P(entry->f_44 , entry4);
  if (entry4 != 0)
  {
    entry4->f_4 = entry4->f_4 + 1;
  }
  entry->f_48 = object->f_8;
  entry4 = GT_LOAD_P(GenObj_r3_rows_0015d928_tmp2, object->f_c);
  GT_STORE_P(entry->f_4c , entry4);
  if (entry4 != 0)
  {
    entry4->f_4 = entry4->f_4 + 1;
  }
  gen_callee_0038fcd8(((void *) entry) + 0x50, value2, frame.f_40);
  entry->f_54 = value3;
  entry->f_58 = value4;
  entry->f_5c = value6;
  entry->f_64 = 0;
  entry->f_68 = 0;
  entry4 = GT_LOAD_P(GenObj_r3_rows_0015d928_tmp2, object5->f_0);
  gen_callee_00330888(entry4);
  entry4->f_2c = entry4->f_2c + 1;
  gen_callee_00330b24(entry4);
  GT_STORE_P(frame.f_3c , entry);
  gen_callee_00330888(entry4);
  entry4->f_2c = entry4->f_2c + 1;
  gen_callee_00330b24(entry4);
  gen_callee_00330888(entry4);
  entry4->f_2c = entry4->f_2c + 1;
  gen_callee_00330b24(entry4);
  entry2 = gen_callee_0035e344(0x14);
  entry2->f_4 = 1;
  entry2->f_8 = 1;
  GT_STORE_P(entry2->f_0 , (void *) gen_tbl_004c2910);
  GT_STORE_P(entry2->f_c , entry);
  GT_STORE_P(entry2->f_10 , entry4);
  gen_callee_00330888(entry4);
  entry4->f_2c = entry4->f_2c + 1;
  gen_callee_00330b24(entry4);
  GT_STORE_P(frame.f_38[0] , (void *) entry2);
  gen_callee_00330888(entry4);
  if (entry4->f_2c == 0)
  {
    gen_callee_00330b24(entry4);
    entry3 = (void *) GT_LOAD_P(void, entry4->f_38_ptr);
    if (entry3 != 0)
    {
      GT_LOAD_FN(GenVfn_0015d928_2, GT_LOAD_P(GenVt_0015d928_ptr4, entry3->f_0)->f_0)(entry3, GT_LOAD_P(void, entry4->f_34_ptr));
      entry4->f_38 = 0;
      entry4->f_34 = 0;
    }
    gen_callee_00324be0(entry4);
    gen_callee_00360654(entry4);
  }
  else
  {
    entry3 = 0;
    entry2 = 0;
    entry4->f_2c = entry4->f_2c + (-1);
    if (entry4->f_2c == 0)
    {
      handle = (void *) GT_LOAD_P(void, entry4->f_34_ptr);
      if (handle != 0)
      {
        entry3 = (void *) GT_LOAD_P(void, entry4->f_38_ptr);
        entry4->f_34 = 0;
        entry4->f_38 = 0;
        entry2 = (void *) handle;
      }
      if (entry4->f_30 != '\0')
      {
        gen_callee_00330c1c(entry4);
      }
    }
    gen_callee_00330b24(entry4);
    if (entry2 != 0)
    {
      GT_LOAD_FN(GenVfn_0015d928_1, GT_LOAD_P(GenVt_0015d928_ptr2, entry2->f_0)->f_8)(entry2);
    }
    if (entry3 != 0)
    {
      GT_LOAD_FN(GenVfn_0015d928_2, GT_LOAD_P(GenVt_0015d928_ptr4, entry3->f_0)->f_0)(entry3, entry2);
    }
  }
  if (GT_LOAD_P(GenObj_r3_rows_0015d928_ptr, frame.f_38[0]) == 0)
  {
    GT_LOAD_FN(GenVfn_0015d928_1, GT_LOAD_P(GenVt_0015d928_ptr, entry->f_0)->f_4)(entry);
  }
  gen_callee_00330888(entry4);
  if (entry4->f_2c == 0)
  {
    gen_callee_00330b24(entry4);
    entry3 = (void *) GT_LOAD_P(void, entry4->f_38_ptr);
    if (entry3 != 0)
    {
      GT_LOAD_FN(GenVfn_0015d928_2, GT_LOAD_P(GenVt_0015d928_ptr4, entry3->f_0)->f_0)(entry3, GT_LOAD_P(void, entry4->f_34_ptr));
      entry4->f_38 = 0;
      entry4->f_34 = 0;
    }
    gen_callee_00324be0(entry4);
    gen_callee_00360654(entry4);
  }
  else
  {
    entry3 = 0;
    entry2 = 0;
    entry4->f_2c = entry4->f_2c + (-1);
    if (entry4->f_2c == 0)
    {
      handle = (void *) GT_LOAD_P(void, entry4->f_34_ptr);
      if (handle != 0)
      {
        entry3 = (void *) GT_LOAD_P(void, entry4->f_38_ptr);
        entry4->f_34 = 0;
        entry4->f_38 = 0;
        entry2 = (void *) handle;
      }
      if (entry4->f_30 != '\0')
      {
        gen_callee_00330c1c(entry4);
      }
    }
    gen_callee_00330b24(entry4);
    if (entry2 != 0)
    {
      GT_LOAD_FN(GenVfn_0015d928_1, GT_LOAD_P(GenVt_0015d928_ptr2, entry2->f_0)->f_8)(entry2);
    }
    if (entry3 != 0)
    {
      GT_LOAD_FN(GenVfn_0015d928_2, GT_LOAD_P(GenVt_0015d928_ptr4, entry3->f_0)->f_0)(entry3, entry2, entry);
    }
  }
  gen_callee_003dc828(frame.f_38, &entry->f_20, entry);
  gen_callee_003de7c4(GT_LOAD_P(GenObj_r3_rows_0015d928_ptr, frame.f_3c));
  entry = GT_LOAD_P(GenObj_r3_rows_0015d928_ptr, frame.f_38[0]);
    if ((GT_LOAD_P(GenObj_r3_rows_0015d928_ptr, frame.f_38[0]) != 0) && ((offset = GT_LOAD_P(GenObj_r3_rows_0015d928_ptr, frame.f_38[0])->f_4, GT_LOAD_P(GenObj_r3_rows_0015d928_ptr, frame.f_38[0])->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_0015d928_1, GT_LOAD_P(GenVt_0015d928_ptr, GT_LOAD_P(GenObj_r3_rows_0015d928_ptr, frame.f_38[0])->f_0)->f_8)(GT_LOAD_P(GenObj_r3_rows_0015d928_ptr, frame.f_38[0]));
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0015d928_1, GT_LOAD_P(GenVt_0015d928_ptr, entry->f_0)->f_c)(entry);
    }
  }
  gen_callee_00330888(entry4);
  if (entry4->f_2c == 0)
  {
    gen_callee_00330b24(entry4);
    entry3 = (void *) GT_LOAD_P(void, entry4->f_38_ptr);
    if (entry3 != 0)
    {
      GT_LOAD_FN(GenVfn_0015d928_2, GT_LOAD_P(GenVt_0015d928_ptr4, entry3->f_0)->f_0)(entry3, GT_LOAD_P(void, entry4->f_34_ptr));
      entry4->f_38 = 0;
      entry4->f_34 = 0;
    }
    gen_callee_00324be0(entry4);
    gen_callee_00360654(entry4);
  }
  else
  {
    entry3 = 0;
    entry = 0;
    entry4->f_2c = entry4->f_2c + (-1);
    if (entry4->f_2c == 0)
    {
      entry2 = (void *) GT_LOAD_P(void, entry4->f_34_ptr);
      if (entry2 != 0)
      {
        entry3 = (void *) GT_LOAD_P(void, entry4->f_38_ptr);
        entry4->f_34 = 0;
        entry4->f_38 = 0;
        entry = (void *) entry2;
      }
      if (entry4->f_30 != '\0')
      {
        gen_callee_00330c1c(entry4);
      }
    }
    gen_callee_00330b24(entry4);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_0015d928_1, GT_LOAD_P(GenVt_0015d928_ptr, entry->f_0)->f_8)(entry);
    }
    if (entry3 != 0)
    {
      GT_LOAD_FN(GenVfn_0015d928_2, GT_LOAD_P(GenVt_0015d928_ptr4, entry3->f_0)->f_0)(entry3, entry);
    }
  }
  if ((entry5 != 0) && ((entry4 = GT_LOAD_P(GenObj_r3_rows_0015d928_tmp2, entry5->f_4), GT_STORE_P(entry5->f_4 , ((void *) entry4) + (-1)), entry4 == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_0015d928_1, GT_LOAD_P(GenVt_0015d928_ptr5, entry5->f_0)->f_8)(entry5);
    entry4 = GT_LOAD_P(GenObj_r3_rows_0015d928_tmp2, entry5->f_8);
    GT_STORE_P(entry5->f_8 , ((void *) entry4) + (-1));
    if (entry4 == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0015d928_1, GT_LOAD_P(GenVt_0015d928_ptr5, entry5->f_0)->f_c)(entry5);
    }
  }
  return;
}
