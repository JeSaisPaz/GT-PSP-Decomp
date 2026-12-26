/* GT PSP EBOOT 0x0005fd8c - leaf helper */
#include "gen_sg2_c2.h"
#include "../include/gt_div.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c2_0005fd8c(GenObj_sg2_c2_arg0_8c2a07 *value, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6)
{
  GenFrame_0005fd8c frame;
  void *cursor;
  s32 offset;
  GenObj_sg2_c2_0005fd8c_ptr *entry;
  GenObj_sg2_c2_0005fd8c_ptr2 *entry2;
  void *handle;
  GenObj_sg2_c2_0005fd8c_ptr3 *entry3;
  GenObj_sg2_c2_0005fd8c_ptr4 *entry4;
  GenObj_sg2_c2_0005fd8c_obj1 *cursor2;
  handle = &value->f_4490;
  cursor = gen_callee_04b9cd_0015e4fc(handle);
  if (cursor != 0)
  {
    return;
  }
  frame.f_ac = value3 + value4;
  frame.f_a8 = value5 + value6;
  entry4 = (void *) (&value->f_4494);
  gen_callee_d35555_0015f418(&frame.f_78, &frame.f_ac);
  entry3 = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_74);
  value->f_4490 = frame.f_78;
  if (((void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_74)) != GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr4, value->f_4494))
  {
    if (GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_74) != 0)
    {
      ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_74))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_74))[1]) + 1));
    }
    entry = (void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, entry4->f_0);
    if (entry == 0)
    {
      label_1:
      GT_STORE_P(entry4->f_0_ptr1 , entry3);

    }
    else
    {
      cursor = GT_LOAD_P(void, entry->f_4);
      GT_STORE_P(entry->f_4_ptr1 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr, entry->f_0)->f_8)(entry);
        cursor = GT_LOAD_P(void, entry->f_8_ptr1);
        GT_STORE_P(entry->f_8_ptr2 , cursor + (-1));
        if (cursor == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr, entry->f_0)->f_c)(entry);
          goto label_1;
        }
        GT_STORE_P(entry4->f_0_ptr1 , entry3);
      }
      else
      {
        GT_STORE_P(entry4->f_0_ptr1 , GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_74));
      }
    }
  }
  entry3 = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_6c);
  value->f_4498 = frame.f_70;
  entry4 = (void *) (&value->f_449c);
  if (((void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_6c)) != GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr4, value->f_449c))
  {
    if (GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_6c) == 0)
    {
      entry = (void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, entry4->f_0);
    }
    else
    {
      ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_6c))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_6c))[1]) + 1));
      entry = (void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, entry4->f_0);
    }
    if (entry == 0)
    {
      label_2:
      GT_STORE_P(entry4->f_0_ptr1 , entry3);

    }
    else
    {
      cursor = GT_LOAD_P(void, entry->f_4);
      GT_STORE_P(entry->f_4_ptr1 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr, entry->f_0)->f_8)(entry);
        cursor = GT_LOAD_P(void, entry->f_8_ptr1);
        GT_STORE_P(entry->f_8_ptr2 , cursor + (-1));
        if (cursor == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr, entry->f_0)->f_c)(entry);
          goto label_2;
        }
        GT_STORE_P(entry4->f_0_ptr1 , entry3);
      }
      else
      {
        GT_STORE_P(entry4->f_0_ptr1 , GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_6c));
      }
    }
    entry3 = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_6c);
  }
  if (entry3 == 0)
  {
    label_3:
    entry3 = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_74);

  }
  else
  {
    cursor = GT_LOAD_P(void, entry3->f_4);
    GT_STORE_P(entry3->f_4_ptr1 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr3, entry3->f_0)->f_8)(entry3);
      cursor = GT_LOAD_P(void, entry3->f_8);
      GT_STORE_P(entry3->f_8_ptr1 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr3, entry3->f_0)->f_c)(entry3);
        goto label_3;
      }
      entry3 = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_74);
    }
    else
    {
      entry3 = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_74);
    }
  }
  if ((entry3 != 0) && ((cursor = GT_LOAD_P(void, entry3->f_4), GT_STORE_P(entry3->f_4_ptr1 , cursor + (-1)), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr3, entry3->f_0)->f_8)(entry3);
    cursor = GT_LOAD_P(void, entry3->f_8);
    GT_STORE_P(entry3->f_8_ptr1 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr3, entry3->f_0)->f_c)(entry3);
    }
  }
  frame.f_b0 = gt_sdiv(value5, value2);
  entry3 = (void *) (((void *) value) + 0x44a0);
  frame.f_68 = 0;
  GT_STORE_P(frame.f_64 , 0);
  GT_STORE_P(frame.f_60 , 0);
  frame.f_5c = 0;
  GT_STORE_P(frame.f_58 , 0);
  frame.f_54 = 0;
  GT_STORE_P(frame.f_50 , 0);
  frame.f_b4 = gt_sdiv(value3, value2);
  gen_callee_b7782b_0038c4d8(&frame.f_68, value2);
  cursor = 0;
  if (0 < value2)
  {
    do
    {
      gen_callee_3dcbbc_0015eac0(&frame.f_88, handle, &frame.f_b4);
      if (((void *) GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005fd8c_1, frame.f_64)) == GT_LOAD_P(u32, frame.f_60))
      {
        gen_callee_b98870_0038b81c(&frame.f_68, GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005fd8c_1, frame.f_64), &frame.f_88);
      }
      else
      {
        if (GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005fd8c_1, frame.f_64) != 0)
        {
          GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005fd8c_1, frame.f_64)->f_0 = frame.f_88;
          ((u32 *) GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005fd8c_1, frame.f_64))[1] = (u32)(__INTPTR_TYPE__) ((void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_84));
          if (GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_84) != 0)
          {
            ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_84))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_84))[1]) + 1));
          }
          ((u32 *) GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005fd8c_1, frame.f_64))[2] = (u32)(__INTPTR_TYPE__) ((GenObj_sg2_c2_GenObjNest_0005fd8c_1 *)(__INTPTR_TYPE__) frame.f_80);
          ((u32 *) GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005fd8c_1, frame.f_64))[3] = (u32)(__INTPTR_TYPE__) ((void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_7c));
          if (GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_7c) != 0)
          {
            ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_7c))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_7c))[1]) + 1));
          }
        }
        GT_STORE_P(frame.f_64 , (GenObj_sg2_c2_GenObjNest_0005fd8c_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005fd8c_1, frame.f_64)) + 16));
      }
      entry = (void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_7c);
      if ((GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_7c) != 0) && ((cursor2 = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_7c))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_7c))[1] = (u32)(__INTPTR_TYPE__) ((void *) (((u8 *) cursor2) + (-1))), cursor2 == ((void *) 1))))
      {
        GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_obj1, ((GenObj_sg2_c2_0005fd8c_obj1 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_7c))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_7c));
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr, entry->f_0)->f_c)(entry);
        }
      }
      entry = (void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_84);
      if ((GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_84) != 0) && ((cursor2 = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_84))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_84))[1] = (u32)(__INTPTR_TYPE__) ((void *) (((u8 *) cursor2) + (-1))), cursor2 == ((void *) 1))))
      {
        GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_obj2, ((GenObj_sg2_c2_0005fd8c_obj2 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_84))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_c2_0005fd8c_obj1, frame.f_84));
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr, entry->f_0)->f_c)(entry);
        }
      }
      cursor = cursor + 1;
    }
    while (((u32) value2) != ((u32)(__INTPTR_TYPE__) cursor));
  }
  frame.f_bc = gen_callee_5e9f2d_0015e6c8(handle);
  frame.f_40 = frame.f_bc;
  gen_callee_68734d_0015eac0(&frame.f_98, handle, &frame.f_bc);
  entry2 = (void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58);
  entry = (void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr2, frame.f_94);
  frame.f_5c = frame.f_98;
  if (((void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr2, frame.f_94)) != GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58))
  {
    if (GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr2, frame.f_94) != 0)
    {
      ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr2, frame.f_94))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr2, frame.f_94))[1]) + 1));
    }
    if (GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58) == 0)
    {
      label_4:
      GT_STORE_P(frame.f_58 , (void *) entry);

    }
    else
    {
      cursor = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58))[1];
      ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58))[1] = (u32)(__INTPTR_TYPE__) ((void *) (cursor + (-1)));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_obj3, ((GenObj_sg2_c2_0005fd8c_obj3 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58));
        cursor = GT_LOAD_P(void, entry2->f_8);
        GT_STORE_P(entry2->f_8_ptr1 , cursor + (-1));
        if (cursor == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr2, entry2->f_0)->f_c)(entry2);
          goto label_4;
        }
        GT_STORE_P(frame.f_58 , (void *) entry);
      }
      else
      {
        GT_STORE_P(frame.f_58 , (void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr2, frame.f_94));
      }
    }
  }
  entry2 = (void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50);
  entry = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr, frame.f_8c);
  frame.f_54 = frame.f_90;
  if (((void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr, frame.f_8c)) != GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50))
  {
    if (GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr, frame.f_8c) != 0)
    {
      ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr, frame.f_8c))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr, frame.f_8c))[1]) + 1));
    }
    if ((GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50) != 0) && ((cursor = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50))[1] = (u32)(__INTPTR_TYPE__) ((void *) (cursor + (-1))), cursor == ((void *) 1))))
    {
      GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_obj4, ((GenObj_sg2_c2_0005fd8c_obj4 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50));
      cursor = GT_LOAD_P(void, entry2->f_8);
      GT_STORE_P(entry2->f_8_ptr1 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr2, entry2->f_0)->f_c)(entry2);
      }
    }
    GT_STORE_P(frame.f_50 , (void *) entry);
    entry = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr, frame.f_8c);
  }
  if (entry == 0)
  {
    label_5:
    entry2 = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr2, frame.f_94);

  }
  else
  {
    cursor = GT_LOAD_P(void, entry->f_4);
    GT_STORE_P(entry->f_4_ptr1 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr, entry->f_0)->f_8)(entry);
      cursor = GT_LOAD_P(void, entry->f_8_ptr1);
      GT_STORE_P(entry->f_8_ptr2 , cursor + (-1));
      entry2 = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr2, frame.f_94);
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr, entry->f_0)->f_c)(entry);
        goto label_5;
      }
    }
    else
    {
      entry2 = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr2, frame.f_94);
    }
  }
  if ((entry2 != 0) && ((cursor = GT_LOAD_P(void, entry2->f_4), GT_STORE_P(entry2->f_4_ptr1 , cursor + (-1)), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr2, entry2->f_0)->f_8)(entry2);
    cursor = GT_LOAD_P(void, entry2->f_8);
    GT_STORE_P(entry2->f_8_ptr1 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr2, entry2->f_0)->f_c)(entry2);
    }
  }
  if (((void *) entry3) == (&frame.f_68))
    goto label_6;
  frame.f_a4 = entry3->f_0_s32;
  frame.f_a0 = value->f_44a4;
  frame.f_9c = value->f_44a8;
  entry3->f_0_s32 = 0;
  value->f_44a4 = 0;
  value->f_44a8 = 0;
  gen_callee_01936d_0038be44(frame.f_a4, frame.f_a0, frame.f_bf);
  if (frame.f_a4 != 0)
  {
    gen_callee_08a98b_00331254(frame.f_a4, &frame.f_68);
  }
  gen_callee_0fc5e0_0038c024(entry3, &frame.f_68);
  entry3 = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58);
  value->f_44ac = frame.f_5c;
  entry4 = (void *) (&value->f_44b0);
  if (((void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58)) != GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr4, value->f_44b0))
  {
    if (GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58) != 0)
    {
      ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58))[1]) + 1));
    }
    entry = (void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, entry4->f_0);
    if (entry == 0)
    {
      label_7:
      GT_STORE_P(entry4->f_0_ptr1 , entry3);

    }
    else
    {
      cursor = GT_LOAD_P(void, entry->f_4);
      GT_STORE_P(entry->f_4_ptr1 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr, entry->f_0)->f_8)(entry);
        cursor = GT_LOAD_P(void, entry->f_8_ptr1);
        GT_STORE_P(entry->f_8_ptr2 , cursor + (-1));
        if (cursor == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr, entry->f_0)->f_c)(entry);
          goto label_7;
        }
        GT_STORE_P(entry4->f_0_ptr1 , entry3);
      }
      else
      {
        GT_STORE_P(entry4->f_0_ptr1 , GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58));
      }
    }
  }
  entry3 = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50);
  entry4 = (void *) (&value->f_44b8);
  value->f_44b4 = frame.f_54;
  if (((void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50)) == GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr4, value->f_44b8))
    goto label_6;
  if (GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50) == 0)
  {
    entry = (void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, entry4->f_0);
  }
  else
  {
    ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50))[1]) + 1));
    entry = (void *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, entry4->f_0);
  }
  if (entry != 0)
  {
    cursor = GT_LOAD_P(void, entry->f_4);
    GT_STORE_P(entry->f_4_ptr1 , cursor + (-1));
    if (cursor != ((void *) 1))
    {
      GT_STORE_P(entry4->f_0_ptr1 , GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50));
      goto label_6;
    }
    GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr, entry->f_0)->f_8)(entry);
    cursor = GT_LOAD_P(void, entry->f_8_ptr1);
    GT_STORE_P(entry->f_8_ptr2 , cursor + (-1));
    if (cursor != ((void *) 1))
    {
      GT_STORE_P(entry4->f_0_ptr1 , entry3);
      goto label_6;
    }
    GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr, entry->f_0)->f_c)(entry);
  }
  GT_STORE_P(entry4->f_0_ptr1 , entry3);
  label_6:
  entry3 = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50);

  if ((GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50) != 0) && ((cursor = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50))[1] = (u32)(__INTPTR_TYPE__) ((void *) (cursor + (-1))), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_obj4, ((GenObj_sg2_c2_0005fd8c_obj4 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_50));
    cursor = GT_LOAD_P(void, entry3->f_8);
    GT_STORE_P(entry3->f_8_ptr1 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr3, entry3->f_0)->f_c)(entry3);
    }
  }
  entry3 = GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58);
  if ((GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58) != 0) && ((cursor = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58))[1], ((u32 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58))[1] = (u32)(__INTPTR_TYPE__) ((void *) (cursor + (-1))), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_obj3, ((GenObj_sg2_c2_0005fd8c_obj3 *) GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_c2_0005fd8c_ptr3, frame.f_58));
    cursor = GT_LOAD_P(void, entry3->f_8);
    GT_STORE_P(entry3->f_8_ptr1 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0005fd8c_1, GT_LOAD_P(GenVt_0005fd8c_ptr3, entry3->f_0)->f_c)(entry3);
    }
  }
  gen_callee_ca6df8_0038be44(frame.f_68, GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005fd8c_1, frame.f_64), &frame.f_c0);
  if (frame.f_68 != 0)
  {
    gen_callee_9c76c8_00331254((s32) ((__INTPTR_TYPE__) frame.f_68));
  }
  return;
}
