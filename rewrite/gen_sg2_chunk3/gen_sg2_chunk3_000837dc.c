/* GT PSP EBOOT 0x000837dc - leaf helper */
#include "gen_sg2_chunk3.h"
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

void gen_sg2_chunk3_000837dc(GenObj_sg2_chunk3_arg0_7990e9 *value, GenObj_sg2_chunk3_arg1_f90612 *value2, GenObj_sg2_chunk3_arg2_2e892f *object3)
{
  GenFrame_000837dc frame;
  u8 word;
  u8 word2;
  u8 word3;
  s32 state;
  u32 result;
  u32 offset;
  GenObj_sg2_chunk3_000837dc_tmp4 *entry;
  GenObj_sg2_chunk3_000837dc_ptr *entry2;
  s32 state2;
  GenObj_sg2_chunk3_000837dc_ptr2 *entry3;
  u32 state3;
  u32 offset2;
  GenObj_sg2_chunk3_000837dc_ptr3 *entry4;
  if ((((u32)(__INTPTR_TYPE__) object3) == 0) || (((GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, value2->f_4)->f_24 - GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, value2->f_4)->f_20) >> 4) == 0))
  {
    gen_callee_c486f3_003a3b0c(&value->f_8, GT_LOAD_P(void, value->f_8_ptr), GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, value->f_c));
    entry2 = (void *) GT_LOAD_P(void, value->f_1c_ptr);
    value->f_18 = 0;
    value->f_1c = 0;
    if (((u32)(__INTPTR_TYPE__) entry2) == 0)
    {
      return;
    }
    entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry2->f_4);
    GT_STORE_P(entry2->f_4_ptr3 , ((void *) entry) + (-1));
    if (entry != ((void *) 1))
    {
      return;
    }
    GT_LOAD_FN(GenVfn_000837dc_4, GT_LOAD_P(GenVt_000837dc_ptr, entry2->f_0)->f_8)(entry2, 0, 0);
    entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry2->f_8);
    GT_STORE_P(entry2->f_8_ptr3 , ((void *) entry) + (-1));
    if (entry == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_000837dc_3, GT_LOAD_P(GenVt_000837dc_ptr, entry2->f_0)->f_c)(entry2, 0, 0);
      return;
    }
    return;
  }
  offset = GT_LOAD_FN(GenVfn_000837dc_7, GT_LOAD_P(GenVt_000837dc_object3, object3->f_0)->f_8)(object3);
  entry2 = (void *) (&value->f_8);
  entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, value->f_c);
  frame.f_70 = 0;
  frame.f_6c = 0;
  if (offset < ((u32) (((u32) (((s32) (((s32)(__INTPTR_TYPE__) ((void *) entry)) - value->f_8)) >> 3)))))
  {
    gen_callee_3b1966_003a3b0c(entry2, (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, value->f_8_ptr)) + (offset * 8)), GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, value->f_c));
  }
  else
  {
    gen_callee_90a749_003a42a8(entry2, entry, offset - (((u32) (((s32) (((u8 *) entry) - ((u8 *) GT_LOAD_P(void, entry2->f_0_ptr2)))) >> 3))), &frame.f_70);
  }
  gen_callee_c1cf64_000835cc(&frame.f_70);
  word = 1;
  word2 = 1;
  if (0 < ((s32) offset))
  {
    offset2 = 0;
    (void) entry;
    do
    {
      entry2 = (void *) GT_LOAD_FN(GenVfn_000837dc_8, GT_LOAD_P(GenVt_000837dc_object3, object3->f_0)->f_1c)(object3, offset2);
      entry = (void *)(__INTPTR_TYPE__) GT_LOAD_FN(GenVfn_000837dc_9, GT_LOAD_P(GenVt_000837dc_object3, object3->f_0)->f_20)(object3, offset2);
      entry3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, value->f_8_ptr)) + (offset2 * 8));
      if (entry3->f_0_s32 != 0)
      {
        if (((u32)(__INTPTR_TYPE__) entry) == 0)
        {
          entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry3->f_4);
        }
        else
          if (((u32)(__INTPTR_TYPE__) entry2) == 0)
        {
          entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry3->f_4);
        }
        else
        {
          entry = (void *) GT_LOAD_FN(GenVfn_000837dc_5, GT_LOAD_P(GenVt_000837dc_ptr, entry2->f_0)->f_24)(entry2);
          if (((u32)(__INTPTR_TYPE__) entry) == 0)
            goto label_1;
          entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry3->f_4);
        }
        entry3->f_0_s32 = 0;
        GT_STORE_P(entry3->f_4 , 0);
        if ((((u32)(__INTPTR_TYPE__) entry2) != 0) && ((entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry2->f_4), GT_STORE_P(entry2->f_4_ptr1 , (GenObj_sg2_chunk3_000837dc_tmp4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + (-1))), entry == ((void *) 1))))
        {
          GT_LOAD_FN(GenVfn_000837dc_4, GT_LOAD_P(GenVt_000837dc_ptr, entry2->f_0)->f_8)(entry2, 0, 0);
          entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry2->f_8);
          GT_STORE_P(entry2->f_8_ptr1 , (GenObj_sg2_chunk3_000837dc_tmp4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + (-1)));
          if (entry == ((void *) 1))
          {
            GT_LOAD_FN(GenVfn_000837dc_3, GT_LOAD_P(GenVt_000837dc_ptr, entry2->f_0)->f_c)(entry2, 0, 0);
          }
        }
      }
      label_1:
      offset2 = offset2 + 1;

      if (offset == offset2)
        goto label_2;
      (void) entry;
    }
    while (1);
  }
  label_3:
  entry2 = (void *) GT_LOAD_P(void, value->f_18_ptr);

  if (((u32)(__INTPTR_TYPE__) entry2) == 0)
  {
    label_4:
    if (word2)
      goto label_5;

    entry4 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + 0x1c);
    GT_LOAD_FN(GenVfn_000837dc_1, GT_LOAD_P(GenVt_000837dc_obj1, ((GenObj_sg2_chunk3_000837dc_obj1 *) GT_LOAD_P(void, value->f_20))->f_0)->f_8)(&frame.f_60, GT_LOAD_P(void, value->f_20), GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, value2->f_4));
    entry2 = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, frame.f_5c);
    value->f_18 = frame.f_60;
    if (((void *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, frame.f_5c)) != ((void *) GT_LOAD_P(void, value->f_1c_ptr)))
    {
      if (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, frame.f_5c)) == 0)
      {
        entry3 = (void *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, entry4->f_0);
      }
      else
      {
        ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, frame.f_5c))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, frame.f_5c))[1]) + 1));
        entry3 = (void *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, entry4->f_0);
      }
      if (((u32)(__INTPTR_TYPE__) entry3) == 0)
      {
        label_6:
        GT_STORE_P(entry4->f_0_ptr1 , entry2);

      }
      else
      {
        entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry3->f_4);
        GT_STORE_P(entry3->f_4_ptr1 , (GenObj_sg2_chunk3_000837dc_tmp4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + (-1)));
        if (entry == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_000837dc_3, GT_LOAD_P(GenVt_000837dc_ptr2, entry3->f_0_ptr1)->f_8)(entry3, 0, 0);
          entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry3->f_8);
          GT_STORE_P(entry3->f_8_ptr1 , (GenObj_sg2_chunk3_000837dc_tmp4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + (-1)));
          if (entry == ((void *) 1))
          {
            GT_LOAD_FN(GenVfn_000837dc_3, GT_LOAD_P(GenVt_000837dc_ptr2, entry3->f_0_ptr1)->f_c)(entry3, 0, 0);
            goto label_6;
          }
          GT_STORE_P(entry4->f_0_ptr1 , entry2);
        }
        else
        {
          GT_STORE_P(entry4->f_0_ptr1 , GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, frame.f_5c));
        }
      }
      entry2 = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, frame.f_5c);
    }
    if (((u32)(__INTPTR_TYPE__) entry2) == 0)
    {
      entry2 = (void *) GT_LOAD_P(void, value->f_18_ptr);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry2->f_4);
      GT_STORE_P(entry2->f_4_ptr1 , (GenObj_sg2_chunk3_000837dc_tmp4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + (-1)));
      if (entry == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_000837dc_4, GT_LOAD_P(GenVt_000837dc_ptr, entry2->f_0)->f_8)(entry2, 0, 0);
        entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry2->f_8);
        GT_STORE_P(entry2->f_8_ptr1 , (GenObj_sg2_chunk3_000837dc_tmp4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + (-1)));
        if (entry == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_000837dc_3, GT_LOAD_P(GenVt_000837dc_ptr, entry2->f_0)->f_c)(entry2, 0, 0);
          entry2 = (void *) GT_LOAD_P(void, value->f_18_ptr);
        }
        else
        {
          entry2 = (void *) GT_LOAD_P(void, value->f_18_ptr);
        }
      }
      else
      {
        entry2 = (void *) GT_LOAD_P(void, value->f_18_ptr);
      }
    }
    if (((u32)(__INTPTR_TYPE__) entry2) == 0)
      goto label_5;
  }
  else
  {
    if (word)
    {
      entry3 = (void *) GT_LOAD_P(void, value->f_1c_ptr);
      value->f_18 = 0;
      entry2 = 0;
      value->f_1c = 0;
      if (((u32)(__INTPTR_TYPE__) entry3) != 0)
      {
        entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry3->f_4);
        GT_STORE_P(entry3->f_4_ptr1 , (GenObj_sg2_chunk3_000837dc_tmp4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + (-1)));
        if (entry == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_000837dc_3, GT_LOAD_P(GenVt_000837dc_ptr2, entry3->f_0_ptr1)->f_8)(entry3, value2, object3);
          entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry3->f_8);
          GT_STORE_P(entry3->f_8_ptr1 , (GenObj_sg2_chunk3_000837dc_tmp4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + (-1)));
          if (entry == ((void *) 1))
          {
            GT_LOAD_FN(GenVfn_000837dc_3, GT_LOAD_P(GenVt_000837dc_ptr2, entry3->f_0_ptr1)->f_c)(entry3, 0, 0);
            entry2 = (void *) GT_LOAD_P(void, value->f_18_ptr);
          }
          else
          {
            entry2 = (void *) GT_LOAD_P(void, value->f_18_ptr);
          }
        }
        else
        {
          entry2 = (void *) GT_LOAD_P(void, value->f_18_ptr);
        }
      }
    }
    if (((u32)(__INTPTR_TYPE__) entry2) == 0)
      goto label_4;
  }
  if (!word2)
  {
    GT_LOAD_FN(GenVfn_000837dc_4, GT_LOAD_P(GenVt_000837dc_ptr, entry2->f_0)->f_8)(entry2, value2, object3);
  }
  label_5:
  if (((s32) offset) < 1)
  {
    return;
  }

  offset2 = 0;
  (void) entry;
  do
  {
    entry4 = (void *) (GT_LOAD_P(void, value->f_8_ptr) + (offset2 * 8));
    entry = (void *) GT_LOAD_FN(GenVfn_000837dc_8, GT_LOAD_P(GenVt_000837dc_object3, object3->f_0)->f_1c)(object3, offset2);
    state = GT_LOAD_FN(GenVfn_000837dc_9, GT_LOAD_P(GenVt_000837dc_object3, object3->f_0)->f_20)(object3, offset2);
    result = GT_LOAD_FN(GenVfn_000837dc_9, GT_LOAD_P(GenVt_000837dc_object3, object3->f_0)->f_24)(object3, offset2);
    entry2 = (void *) GT_LOAD_FN(GenVfn_000837dc_8, GT_LOAD_P(GenVt_000837dc_object3, object3->f_0)->f_18)(object3, offset2);
    state2 = -1;
    if (((u32)(__INTPTR_TYPE__) entry2) != 0)
    {
      state2 = GT_LOAD_FN(GenVfn_000837dc_4, GT_LOAD_P(GenVt_000837dc_ptr, entry2->f_0)->f_8)(entry2, 0, 0);
    }
    if ((((u32)(__INTPTR_TYPE__) entry) != 0) && (state != 0))
    {
      entry2 = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, entry4->f_0);
      if (((u32)(__INTPTR_TYPE__) entry2) == 0)
      {
        if ((-1) < state2)
        {
          entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, value2->f_4);
          if (state2 < ((entry->f_24 - entry->f_20) >> 4))
          {
            GT_LOAD_FN(GenVfn_000837dc_2, GT_LOAD_P(GenVt_000837dc_obj2, ((GenObj_sg2_chunk3_000837dc_obj2 *) GT_LOAD_P(void, value->f_14))->f_0)->f_8)(&frame.f_68, GT_LOAD_P(void, value->f_14), state, entry->f_20 + (state2 * 0x10), ((void *) entry) + 0x10);
            entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_64);
            GT_STORE_P(frame.f_50 , (void *) (entry4 + 1));
            GT_STORE_P(entry4->f_0_ptr2 , GT_LOAD_P(void, frame.f_68));
            if (GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_64) != GT_LOAD_P(void, entry4->f_4))
            {
              if (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_64)) != 0)
              {
                ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_64))[1] = (u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_64))[1] + 1));
              }
              entry3 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr2, frame.f_50)->f_0_ptr3);
              if ((((u32)(__INTPTR_TYPE__) entry3) != 0) && ((entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry3->f_4), GT_STORE_P(entry3->f_4_ptr1 , ((void *) entry) + (-1)), entry == ((void *) 1))))
              {
                GT_STORE_P(frame.f_40 , (void *) entry3);
                GT_LOAD_FN(GenVfn_000837dc_3, GT_LOAD_P(GenVt_000837dc_ptr2, entry3->f_0_ptr1)->f_8)(entry3, 0, 0);
                entry = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_40))[2];
                ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_40))[2] = (u32)(__INTPTR_TYPE__) ((void *) (((u8 *) entry) + (-1)));
                if (entry == ((void *) 1))
                {
                  GT_LOAD_FN(GenVfn_000837dc_3, GT_LOAD_P(GenVt_000837dc_obj3, ((GenObj_sg2_chunk3_000837dc_obj3 *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_40))->f_0)->f_c)(GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_40), 0, 0);
                }
              }
              GT_STORE_P(GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr2, frame.f_50)->f_0 , entry2);
            }
            entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_64);
            if (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_64)) == 0)
            {
              entry2 = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, entry4->f_0);
            }
            else
            {
              entry = (void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_64))[1];
              ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_64))[1] = (u32)(__INTPTR_TYPE__) ((void *) (((u8 *) entry) + (-1)));
              if (entry == ((void *) 1))
              {
                GT_LOAD_FN(GenVfn_000837dc_3, GT_LOAD_P(GenVt_000837dc_obj4, ((GenObj_sg2_chunk3_000837dc_obj4 *) GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_64))->f_0)->f_8)(GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, frame.f_64), value2, object3);
                entry = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_tmp4, entry2->f_8);
                GT_STORE_P(entry2->f_8_ptr1 , ((void *) entry) + (-1));
                if (entry == ((void *) 1))
                {
                  GT_LOAD_FN(GenVfn_000837dc_3, GT_LOAD_P(GenVt_000837dc_ptr, entry2->f_0)->f_c)(entry2, 0, 0);
                  entry2 = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, entry4->f_0);
                }
                else
                {
                  entry2 = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, entry4->f_0);
                }
              }
              else
              {
                entry2 = GT_LOAD_P(GenObj_sg2_chunk3_000837dc_ptr, entry4->f_0);
              }
            }
            if (((u32)(__INTPTR_TYPE__) entry2) != 0)
            {
              entry = (void *) GT_LOAD_P(void, value->f_18_ptr);
              goto label_7;
            }
          }
        }
      }
      else
      {
        entry = (void *) GT_LOAD_P(void, value->f_18_ptr);
        label_7:
        if (((u32)(__INTPTR_TYPE__) entry) != 0)
        {
          GT_LOAD_FN(GenVfn_000837dc_6, GT_LOAD_P(GenVt_000837dc_ptr, entry2->f_0)->f_1c)(entry2, value2, state, result);
        }

      }
    }
    offset2 = offset2 + 1;
    if (offset == offset2)
    {
      return;
    }
    (void) entry;
  }
  while (1);
  label_2:
  word = 1;

  word2 = 1;
  offset2 = 0;
  do
  {
    if ((*((s32 *) ((offset2 * 8) + GT_LOAD_P(void, value->f_8_ptr)))) != 0)
    {
      word = 0;
    }
    entry = (void *) GT_LOAD_FN(GenVfn_000837dc_8, GT_LOAD_P(GenVt_000837dc_object3, object3->f_0)->f_1c)(object3, offset2);
    state3 = offset2 + 1;
    state = GT_LOAD_FN(GenVfn_000837dc_9, GT_LOAD_P(GenVt_000837dc_object3, object3->f_0)->f_20)(object3, offset2);
    word3 = 0;
    if (((u32)(__INTPTR_TYPE__) entry) == 0)
    {
      word3 = word2;
    }
    if (state != 0)
    {
      word2 = word3;
    }
    offset2 = state3;
  }
  while (offset != state3);
  goto label_3;
}
