/* GT PSP EBOOT 0x000abba4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000abba4_op(GenObj_rem_arg0_9f37f3 *value)
{
  GenFrame_000abba4 frame;
  GenObj_rem_000abba4_tmp *entry;
  void *handle;
  u32 result;
  void *cursor;
  GenObj_rem_000abba4_ptr *entry2;
  GenObj_rem_000abba4_obj1 *object;
  void *cursor2;
  GenObj_rem_000abba4_tmp6 *entry3;
  GenObj_rem_000abba4_ptr2 *entry4;
  void *handle2;
  u32 result2;
  u32 len_a;
  u32 len_b;
  s32 ref_cnt;
  if (GT_LOAD_P(GenObj_rem_GenObjNest_000abba4_1, value->f_8)->f_a8 != 0)
  {
    return 2;
  }
  object = (void *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38);
  GT_LOAD_FN(GenVfn_000abba4_1, GT_LOAD_P(GenVt_000abba4_obj1, object->f_0)->f_14)(object, GT_LOAD_P(GenObj_rem_GenObjNest_000abba4_1, value->f_8)->f_b8);
  len_a = GT_LOAD_FN(GenVfn_000abba4_2, GT_LOAD_P(GenVt_000abba4_obj1, object->f_0)->f_18)(object);
  if (len_a != 0)
  {
    handle = (void *) GT_LOAD_FN(GenVfn_000abba4_5, GT_LOAD_P(GenVt_000abba4_obj1, object->f_0)->f_1c)(object);
    result = GT_LOAD_FN(GenVfn_000abba4_2, GT_LOAD_P(GenVt_000abba4_obj1, object->f_0)->f_18)(object);
    entry = gen_callee_76d4e1_002bc3e0(value, handle, result, 0);
    if (entry == 0)
    {
      return 3;
    }
    object = (void *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38);
  }
  value->f_40 = (s32) GT_LOAD_FN(GenVfn_000abba4_2, GT_LOAD_P(GenVt_000abba4_obj1, object->f_0)->f_24)(object);
  value->f_44_u32 = GT_LOAD_FN(GenVfn_000abba4_3, GT_LOAD_P(GenVt_000abba4_obj1, object->f_0)->f_28)(object);
  entry = (void *) GT_LOAD_FN(GenVfn_000abba4_4, GT_LOAD_P(GenVt_000abba4_obj1, object->f_0)->f_2c)(object);
  GT_STORE_P(value->f_5c_ptr3 , (void *) entry);
  if (entry == 0)
  {
    frame.f_40 = value->f_40 + 0x100;
    frame.f_3c = value->f_44 + 0x80;
    if (value->f_44 == 0)
    {
      frame.f_3c = 0;
    }
    if (value->f_40 == 0)
    {
      frame.f_40 = 0;
    }
    entry = GT_LOAD_P(GenObj_rem_000abba4_tmp, value->f_48);
    gen_callee_d35555_0015f418(&frame.f_38, &frame.f_40);
    entry->f_1c = frame.f_38;
    gen_callee_5df9f0_003aaf98(((void *) entry) + 0x20, frame.f_34);
    entry->f_24 = frame.f_30;
    gen_callee_5df9f0_003aaf98(((void *) entry) + 0x28, frame.f_2c);
    gen_callee_e0c334_0038ad98(&frame.f_38);
    entry = GT_LOAD_P(GenObj_rem_000abba4_tmp, value->f_48);
    GT_STORE_P(value->f_5c_ptr3 , (void *) (&entry->f_1c));
  }
  else
  {
    entry = GT_LOAD_P(GenObj_rem_000abba4_tmp, value->f_48);
  }
  entry2 = gen_callee_92e5cf_0015e4ec(GT_LOAD_P(GenObj_rem_000abba4_ptr, value->f_5c));
  entry3 = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry2->f_0);
  handle = (void *) GT_LOAD_P(void, value->f_40_ptr1);
  if (entry3 == 0)
  {
    GT_STORE_P(frame.f_48 , 0);
    GT_STORE_P(frame.f_44 , 0);
  }
  else
  {
    gen_callee_209f0e_00330888(((void *) entry3) + 0x6c);
    cursor = gen_callee_cb480a_00328b18(((void *) entry3) + 8, handle, 0x80);
    gen_callee_fc257e_00330b24(((void *) entry3) + 0x6c);
    entry4 = GT_LOAD_P(GenObj_rem_000abba4_ptr2, entry2->f_4);
    entry3 = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry2->f_0);
    if (entry4 != 0)
    {
      GT_STORE_P(entry4->f_4_ptr2 , ((void *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_4)) + 1);
      entry2 = ((void *) entry4) + 4;
      GT_STORE_P(entry2->f_0_ptr1 , (void *) (GT_LOAD_P(u8, entry2->f_0) + 1));
      GT_STORE_P(entry2->f_0_ptr1 , (void *) (GT_LOAD_P(u8, entry2->f_0) + 1));
    }
    GT_STORE_P(frame.f_48 , cursor);
    GT_STORE_P(frame.f_44 , gen_callee_0c0786_0035e344(0x18));
    GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44)->f_4 = 1;
    GT_STORE_P(GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44)->f_0 , (GenVt_000abba4_obj2 *) (void *) gen_tbl_004bef90);
    GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44)->f_8 = 1;
    GT_STORE_P(GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44)->f_c , (void *) cursor);
    GT_STORE_P(GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44)->f_10 , (void *) entry3);
    GT_STORE_P(GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44)->f_14 , (void *) entry4);
    if (entry4 != 0)
    {
      GT_STORE_P(entry4->f_4_ptr2 , ((void *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_4)) + 1);
      cursor2 = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_4);
      GT_STORE_P(entry4->f_4_ptr2 , cursor2 + (-1));
      if (cursor2 == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_ptr2, entry4->f_0)->f_8)(entry4);
        cursor2 = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_8);
        GT_STORE_P(entry4->f_8_ptr2 , cursor2 + (-1));
        if (cursor2 == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_ptr2, entry4->f_0)->f_c)(entry4);
        }
      }
    }
    if (GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44) == 0)
    {
      handle2 = ((void *) entry3) + 0x6c;
      gen_callee_209f0e_00330888(handle2);
      gen_callee_c0ed32_00328e7c(((void *) entry3) + 8, cursor);
      cursor2 = gen_callee_757c31_003291a8(((void *) entry3) + 8);
      if (cursor2 == ((void *) GT_LOAD_P(void, entry3->f_68_ptr)))
      {
        gen_callee_dba584_00330ca0(handle2);
      }
      gen_callee_a00204_00330b24(handle2);
    }
    if ((entry4 != 0) && ((entry3 = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_4), GT_STORE_P(entry4->f_4_ptr2 , ((void *) entry3) + (-1)), entry3 == ((void *) 1))))
    {
      GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_ptr2, entry4->f_0)->f_8)(entry4);
      entry3 = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_8);
      GT_STORE_P(entry4->f_8_ptr2 , ((void *) entry3) + (-1));
      if (entry3 == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_ptr2, entry4->f_0)->f_c)(entry4);
      }
    }
    gen_callee_aceece_0038a380(&frame.f_44, cursor, cursor);
    if ((entry4 != 0) && ((entry3 = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_4), GT_STORE_P(entry4->f_4_ptr2 , ((void *) entry3) + (-1)), entry3 == ((void *) 1))))
    {
      GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_ptr2, entry4->f_0)->f_8)(entry4);
      entry3 = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_8);
      GT_STORE_P(entry4->f_8_ptr2 , ((void *) entry3) + (-1));
      if (entry3 == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_ptr2, entry4->f_0)->f_c)(entry4);
      }
    }
  }
  GT_STORE_P(entry->f_8_ptr1 , (void *) GT_LOAD_P(void, frame.f_48));
  gen_callee_1f75d3_003aaf98(((void *) entry) + 0xc, &frame.f_44);
  if (GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44) == 0)
  {
    label_1:
    entry = GT_LOAD_P(GenObj_rem_000abba4_tmp, value->f_48);

  }
  else
  {
    ref_cnt = GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44)->f_4;
    GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44)->f_4 = ref_cnt - 1;
    if (ref_cnt == 1)
    {
      GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_obj2, GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44)->f_0)->f_8)(GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44));
      ref_cnt = GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44)->f_8;
      GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44)->f_8 = ref_cnt - 1;
      if (ref_cnt == 1)
      {
        GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_obj2, GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44)->f_0)->f_c)(GT_LOAD_P(GenObj_rem_000abba4_obj2, frame.f_44));
        goto label_1;
      }
      entry = GT_LOAD_P(GenObj_rem_000abba4_tmp, value->f_48);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_rem_000abba4_tmp, value->f_48);
    }
  }
  entry = (void *) GT_LOAD_P(void, entry->f_8);
  if (entry == 0)
  {
    return 4;
  }
  handle = (void *) GT_LOAD_FN(GenVfn_000abba4_5, GT_LOAD_P(GenVt_000abba4_obj1, ((GenObj_rem_000abba4_obj1 *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38))->f_0)->f_1c)(((GenObj_rem_000abba4_obj1 *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38)));
  result = GT_LOAD_FN(GenVfn_000abba4_2, GT_LOAD_P(GenVt_000abba4_obj1, ((GenObj_rem_000abba4_obj1 *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38))->f_0)->f_18)(((GenObj_rem_000abba4_obj1 *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38)));
  gen_callee_95a13e_00375a88(entry, handle, result);
  cursor2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000abba4_tmp, value->f_48)->f_8);
  len_a = GT_LOAD_FN(GenVfn_000abba4_2, GT_LOAD_P(GenVt_000abba4_obj1, ((GenObj_rem_000abba4_obj1 *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38))->f_0)->f_18)(((GenObj_rem_000abba4_obj1 *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38)));
  len_b = GT_LOAD_FN(GenVfn_000abba4_2, GT_LOAD_P(GenVt_000abba4_obj1, ((GenObj_rem_000abba4_obj1 *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38))->f_0)->f_24)(((GenObj_rem_000abba4_obj1 *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38)));
  result2 = GT_LOAD_FN(GenVfn_000abba4_2, GT_LOAD_P(GenVt_000abba4_obj1, ((GenObj_rem_000abba4_obj1 *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38))->f_0)->f_18)(((GenObj_rem_000abba4_obj1 *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38)));
  entry = gen_callee_76d4e1_002bc3e0(value, ((u8 *) cursor2) + len_a, len_b - result2, 0);
  if (entry == 0)
  {
    return 3;
  }
  if (value->f_44 == 0)
  {
    return 1;
  }
  entry = GT_LOAD_P(GenObj_rem_000abba4_tmp, value->f_48);
  entry2 = gen_callee_349844_0015e4f4(GT_LOAD_P(GenObj_rem_000abba4_ptr, value->f_5c));
  if (GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry2->f_0) == 0)
  {
    GT_STORE_P(frame.f_50 , 0);
    GT_STORE_P(frame.f_4c , 0);
  }
  else
  {
    GT_STORE_P(frame.f_50 , gen_callee_b6f0df_0015e5e0(GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry2->f_0), value->f_44_u32, 0x80));
    entry4 = GT_LOAD_P(GenObj_rem_000abba4_ptr2, entry2->f_4);
    entry3 = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry2->f_0);
    if (entry4 != 0)
    {
      GT_STORE_P(entry4->f_4_ptr1 , (void *) (GT_LOAD_P(u8, entry4->f_4) + 1));
      entry2 = (void *) (((u8 *) entry4) + 4);
      GT_STORE_P(entry2->f_0_ptr1 , (void *) (GT_LOAD_P(u8, entry2->f_0) + 1));
      GT_STORE_P(entry2->f_0_ptr1 , (void *) (GT_LOAD_P(u8, entry2->f_0) + 1));
    }
    GT_STORE_P(frame.f_4c , gen_callee_0c0786_0035e344(0x18));
    GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c)->f_4 = 1;
    GT_STORE_P(GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c)->f_0 , (GenVt_000abba4_obj3 *) (void *) gen_tbl_004befa8);
    GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c)->f_8 = 1;
    GT_STORE_P(GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c)->f_c , GT_LOAD_P(void, frame.f_50));
    GT_STORE_P(GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c)->f_10 , (void *) entry3);
    GT_STORE_P(GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c)->f_14 , (void *) entry4);
    if (entry4 != 0)
    {
      GT_STORE_P(entry4->f_4_ptr1 , (void *) (GT_LOAD_P(u8, entry4->f_4) + 1));
      cursor = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_4);
      GT_STORE_P(entry4->f_4_ptr2 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_ptr2, entry4->f_0)->f_8)(entry4);
        cursor = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_8);
        GT_STORE_P(entry4->f_8_ptr2 , cursor + (-1));
        if (cursor == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_ptr2, entry4->f_0)->f_c)(entry4);
        }
      }
    }
    if (GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c) == 0)
    {
      gen_callee_2c484f_0015e64c(entry3, GT_LOAD_P(void, frame.f_50));
    }
    if ((entry4 != 0) && ((entry3 = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_4), GT_STORE_P(entry4->f_4_ptr1 , ((void *) entry3) + (-1)), entry3 == ((void *) 1))))
    {
      GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_ptr2, entry4->f_0)->f_8)(entry4);
      entry3 = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_8);
      GT_STORE_P(entry4->f_8_ptr1 , ((void *) entry3) + (-1));
      if (entry3 == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_ptr2, entry4->f_0)->f_c)(entry4);
      }
    }
    gen_callee_pp_0038a380(&frame.f_4c, GT_LOAD_P(void, frame.f_50), GT_LOAD_P(void, frame.f_50));
    if ((entry4 != 0) && ((entry3 = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_4), GT_STORE_P(entry4->f_4_ptr1 , ((void *) entry3) + (-1)), entry3 == ((void *) 1))))
    {
      GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_ptr2, entry4->f_0)->f_8)(entry4);
      entry3 = GT_LOAD_P(GenObj_rem_000abba4_tmp6, entry4->f_8);
      GT_STORE_P(entry4->f_8_ptr1 , ((void *) entry3) + (-1));
      if (entry3 == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_ptr2, entry4->f_0)->f_c)(entry4);
      }
    }
  }
  GT_STORE_P(entry->f_10_ptr , GT_LOAD_P(void, frame.f_50));
  gen_callee_5df9f0_003aaf98(((void *) entry) + 0x14, &frame.f_4c);
  if (GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c) != 0)
  {
    ref_cnt = GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c)->f_4;
    GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c)->f_4 = ref_cnt - 1;
    if (ref_cnt != 1)
    {
      entry = GT_LOAD_P(GenObj_rem_000abba4_tmp, value->f_48);
      goto label_2;
    }
    GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_obj3, GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c)->f_0)->f_8)(GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c));
    ref_cnt = GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c)->f_8;
    GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c)->f_8 = ref_cnt - 1;
    if (ref_cnt != 1)
    {
      entry = GT_LOAD_P(GenObj_rem_000abba4_tmp, value->f_48);
      goto label_2;
    }
    GT_LOAD_FN(GenVfn_000abba4_6, GT_LOAD_P(GenVt_000abba4_obj3, GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c)->f_0)->f_c)(GT_LOAD_P(GenObj_rem_000abba4_obj3, frame.f_4c));
  }
  entry = GT_LOAD_P(GenObj_rem_000abba4_tmp, value->f_48);
  label_2:
  entry = (void *) GT_LOAD_P(void, entry->f_10_ptr);

  result2 = 4;
  if (entry != 0)
  {
    result2 = GT_LOAD_FN(GenVfn_000abba4_3, GT_LOAD_P(GenVt_000abba4_obj1, ((GenObj_rem_000abba4_obj1 *) GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38))->f_0)->f_28)(GT_LOAD_P(GenObj_rem_000abba4_tmp6, value->f_38));
    entry = gen_callee_76d4e1_002bc3e0(value, entry, result2, 1);
    result2 = 3;
    if (entry != 0)
    {
      result2 = 1;
    }
  }
  return result2;
}
