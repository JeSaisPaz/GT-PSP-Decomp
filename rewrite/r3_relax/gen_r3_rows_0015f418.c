/* GT PSP EBOOT 0x0015f418 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_0015f418(GenObj_r3_rows_arg0_d8a1b2 *object, GenObj_r3_rows_arg1_127b5d *object2)
{
  GenFrame_0015f418 frame;
  u32 result;
  void *handle;
  GenObj_r3_rows_0015f418_ptr *entry;
  void *cursor;
  GenObj_r3_rows_0015f418_ptr2 *entry2;
  s32 state;
  GenObj_r3_rows_0015f418_ptr3 *entry3;
  s32 count;
  cursor = GT_LOAD_P(void, object2->f_0);
  state = object2->f_4;
  GT_STORE_P(object->f_0 , 0);
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  if (cursor != 0)
  {
    result = gen_callee_003274d8(0x80, cursor);
    gen_callee_003e03e4(frame.f_40, result, gen_func_00331254);
    handle = gen_callee_0035e344(0xa0);
    gen_callee_003e05c4(handle, frame.f_40, cursor, 0);
    GT_STORE_P(frame.f_28 , handle);
    GT_STORE_P(frame.f_24 , gen_callee_0035e344(0x10));
    GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24)->f_4 = 1;
    GT_STORE_P(GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24)->f_c , handle);
    GT_STORE_P(GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24)->f_0 , (void *) gen_tbl_004c2928);
    GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24)->f_8 = 1;
    gen_callee_0038a380(&frame.f_24, handle, handle);
    if ((GT_LOAD_P(GenObj_r3_rows_0015f418_obj1, frame.f_3c) != 0) && ((count = GT_LOAD_P(GenObj_r3_rows_0015f418_obj1, frame.f_3c)->f_4, GT_LOAD_P(GenObj_r3_rows_0015f418_obj1, frame.f_3c)->f_4 = count - 1, count == 1)))
    {
      GT_LOAD_FN(GenVfn_0015f418_1, GT_LOAD_P(GenVt_0015f418_obj1, GT_LOAD_P(GenObj_r3_rows_0015f418_obj1, frame.f_3c)->f_0)->f_8)(GT_LOAD_P(GenObj_r3_rows_0015f418_obj1, frame.f_3c));
      count = GT_LOAD_P(GenObj_r3_rows_0015f418_obj1, frame.f_3c)->f_8;
      GT_LOAD_P(GenObj_r3_rows_0015f418_obj1, frame.f_3c)->f_8 = count - 1;
      if (count == 1)
      {
        GT_LOAD_FN(GenVfn_0015f418_1, GT_LOAD_P(GenVt_0015f418_obj1, GT_LOAD_P(GenObj_r3_rows_0015f418_obj1, frame.f_3c)->f_0)->f_c)(GT_LOAD_P(GenObj_r3_rows_0015f418_obj1, frame.f_3c));
      }
    }
    entry = GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24);
    GT_STORE_P(object->f_0 , GT_LOAD_P(void, frame.f_28));
    entry3 = (void *) (&object->f_4);
    if (((void *) GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24)) != GT_LOAD_P(void, object->f_4_ptr))
    {
      if (GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24) == 0)
      {
        entry2 = (void *) GT_LOAD_P(void, entry3->f_0_ptr);
      }
      else
      {
        GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24)->f_4 = GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24)->f_4 + 1;
        entry2 = (void *) GT_LOAD_P(void, entry3->f_0_ptr);
      }
      if (entry2 == 0)
      {
        label_1:
        GT_STORE_P(entry3->f_0_ptr , entry);

      }
      else
      {
        count = entry2->f_4;
        entry2->f_4 = count - 1;
        if (count == 1)
        {
          GT_LOAD_FN(GenVfn_0015f418_1, GT_LOAD_P(GenVt_0015f418_ptr2, entry2->f_0)->f_8)(entry2);
          count = entry2->f_8;
          entry2->f_8 = count - 1;
          if (count == 1)
          {
            GT_LOAD_FN(GenVfn_0015f418_1, GT_LOAD_P(GenVt_0015f418_ptr2, entry2->f_0)->f_c)(entry2);
            goto label_1;
          }
          GT_STORE_P(entry3->f_0_ptr , entry);
        }
        else
        {
          GT_STORE_P(entry3->f_0_ptr , GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24));
        }
      }
    }
    entry = GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24);
    if ((GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24) != 0) && ((count = GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24)->f_4, GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24)->f_4 = count - 1, count == 1)))
    {
      GT_LOAD_FN(GenVfn_0015f418_1, GT_LOAD_P(GenVt_0015f418_ptr, GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24)->f_0)->f_8)(GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_24));
      count = entry->f_8;
      entry->f_8 = count - 1;
      if (count == 1)
      {
        GT_LOAD_FN(GenVfn_0015f418_1, GT_LOAD_P(GenVt_0015f418_ptr, entry->f_0)->f_c)(entry);
      }
    }
  }
  if (state == 0)
  {
    return;
  }
  result = gen_callee_00355ac8(state);
  gen_callee_003e03e4(frame.f_38, result, gen_func_00355adc);
  gen_callee_003e049c(&frame.f_30, frame.f_38, state, 0);
  entry = GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_2c);
  entry3 = (void *) (&object->f_c);
  object->f_8 = frame.f_30;
  if (((void *) GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_2c)) != GT_LOAD_P(void, object->f_c_ptr))
  {
    if (GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_2c) == 0)
    {
      entry2 = (void *) GT_LOAD_P(void, entry3->f_0_ptr);
    }
    else
    {
      GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_2c)->f_4 = GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_2c)->f_4 + 1;
      entry2 = (void *) GT_LOAD_P(void, entry3->f_0_ptr);
    }
    if (entry2 == 0)
    {
      label_2:
      GT_STORE_P(entry3->f_0_ptr , entry);

    }
    else
    {
      count = entry2->f_4;
      entry2->f_4 = count - 1;
      if (count == 1)
      {
        GT_LOAD_FN(GenVfn_0015f418_1, GT_LOAD_P(GenVt_0015f418_ptr2, entry2->f_0)->f_8)(entry2);
        count = entry2->f_8;
        entry2->f_8 = count - 1;
        if (count == 1)
        {
          GT_LOAD_FN(GenVfn_0015f418_1, GT_LOAD_P(GenVt_0015f418_ptr2, entry2->f_0)->f_c)(entry2);
          goto label_2;
        }
        GT_STORE_P(entry3->f_0_ptr , entry);
      }
      else
      {
        GT_STORE_P(entry3->f_0_ptr , GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_2c));
      }
    }
    entry = GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_2c);
  }
  if (entry != 0)
  {
    count = entry->f_4;
    entry->f_4 = count - 1;
    if (count != 1)
    {
      entry = GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_34);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_0015f418_1, GT_LOAD_P(GenVt_0015f418_ptr, entry->f_0)->f_8)(entry);
    count = entry->f_8;
    entry->f_8 = count - 1;
    if (count != 1)
    {
      entry = GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_34);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_0015f418_1, GT_LOAD_P(GenVt_0015f418_ptr, entry->f_0)->f_c)(entry);
  }
  entry = GT_LOAD_P(GenObj_r3_rows_0015f418_ptr, frame.f_34);
  label_3:
  if ((entry != 0) && ((count = entry->f_4, entry->f_4 = count - 1, count == 1)))
  {
    GT_LOAD_FN(GenVfn_0015f418_1, GT_LOAD_P(GenVt_0015f418_ptr, entry->f_0)->f_8)(entry);
    count = entry->f_8;
    entry->f_8 = count - 1;
    if (count == 1)
    {
      GT_LOAD_FN(GenVfn_0015f418_1, GT_LOAD_P(GenVt_0015f418_ptr, entry->f_0)->f_c)(entry);
    }
  }

  return;
}
