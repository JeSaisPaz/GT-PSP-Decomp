/* GT PSP EBOOT 0x00466c7c - leaf helper */
#include "r8u_t36.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u64 r8u_rest37_00466c7c(u32 value, GenObj_rest37_arg1_ec322b *object2, GenObj_rest37_arg2_ba84ee *object3, GenObj_rest37_arg3_cff0e4 *value4, u32 *object5, u16 *object6)
{
  GenFrame_00466c7c frame;
  s8 state;
  u8 word;
  void *cursor;
  s32 state2;
  u32 state3;
  s8 state4;
  u8 *handle;
  void *handle2;
  GenObj_rest37_00466c7c_ptr2 *entry;
  u32 offset;
  GenObj_rest37_00466c7c_ptr3 *entry2;
  GenObj_rest37_00466c7c_ptr4 *entry3;
  u32 state5;
  GenObj_rest37_00466c7c_tmp6 *entry4;
  GenObj_rest37_00466c7c_ptr5 *entry5;
  u32 state6;
  s32 result;
  (void) value;
  entry3 = GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, object3->f_0);
  state6 = object3->f_4;
  entry2 = GT_LOAD_P(GenObj_rest37_00466c7c_ptr3, object2->f_0);
  state5 = object2->f_4;
  GT_STORE_P(frame.f_44 , object5);
  GT_STORE_P(frame.f_40 , object6);
  cursor = gen_callee_48dab9_003582b0(gen_arrs32_00573484);
  entry5 = (GenObj_rest37_00466c7c_ptr5 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_1, value4->f_6c)->f_c + (R8U_A(cursor) * 4)));
  entry4 = GT_LOAD_P(GenVt_00466c7c_ptr5, entry5->f_0);
  frame.f_34 = 0;
  GT_STORE_P(frame.f_48 , (void *) (&value4->f_6c));
  frame.f_38 = 0;
  if (entry4 == 0)
  {
    entry = gen_callee_0c0786_0035e344(0x68);
    GT_STORE_P(entry->f_0 , gen_tbl_004d7ad8);
    entry->f_4 = 0;
    entry->f_8 = 0;
    entry->f_c = 0;
    entry->f_10 = 0;
    entry->f_14 = 0;
    entry->f_18 = 0;
    entry->f_1c = 0;
    entry->f_20 = 0;
    entry->f_24 = 0;
    entry->f_25 = 0;
    entry->f_64 = 0;
    gen_callee_40a043_004621c4(entry, GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_2, frame.f_48));
    gen_callee_5acde2_003582f8(GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_2, frame.f_48)->f_0, entry, cursor);
    entry4 = GT_LOAD_P(GenVt_00466c7c_ptr5, entry5->f_0);
  }
  GT_STORE_P(frame.f_4c , R8U_P(R8U_A((void *) entry4) + 0x4a));
  frame.f_6c = value4->f_c & 0x4a;
  frame.f_50 = 8;
  if ((frame.f_6c != 0x40) && ((frame.f_50 = 0x10, frame.f_6c != 8)))
  {
    frame.f_50 = 10;
  }
  offset = 0xffffffff;
  entry5 = 0;
  if (entry2 != 0)
  {
    offset = state5;
    entry5 = (void *) entry2;
    if (state5 == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
      {
        offset = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry2->f_8)->f_0;
      }
      else
      {
        offset = GT_LOAD_FN(GenVfn_00466c7c_1, GT_LOAD_P(GenVt_00466c7c_ptr3, entry2->f_0)->f_24)(entry2);
      }
      state5 = offset;
      if (offset == 0xffffffff)
      {
        state5 = 0xffffffff;
        entry5 = 0;
      }
    }
  }
  GT_STORE_P(frame.f_70 , 0);
  state3 = 0xffffffff;
  if (entry3 != 0)
  {
    state3 = state6;
    GT_STORE_P(frame.f_70 , (void *) entry3);
    if (state6 == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry3->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry3->f_c)))
      {
        state3 = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry3->f_8)->f_0;
      }
      else
      {
        state3 = GT_LOAD_FN(GenVfn_00466c7c_1, GT_LOAD_P(GenVt_00466c7c_ptr4, entry3->f_0)->f_24)(entry3);
      }
      state6 = state3;
      GT_STORE_P(frame.f_70 , (void *) entry3);
      if (state3 == 0xffffffff)
      {
        state6 = 0xffffffff;
        GT_STORE_P(frame.f_70 , 0);
      }
    }
  }
  if (offset == 0xffffffff)
  {
    if (state3 != 0xffffffff)
      goto label_1;
    state4 = ((u8) entry4->f_10);
  }
  else
  {
    if (state3 == 0xffffffff)
    {
      label_1:
      cursor = R8U_P(-1);

      if ((entry5 != 0) && ((cursor = R8U_P((s32) ((s8) state5)), state5 == 0xffffffff)))
      {
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
        {
          state5 = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)->f_0;
        }
        else
        {
          state5 = GT_LOAD_FN(GenVfn_00466c7c_1, GT_LOAD_P(GenVt_00466c7c_ptr5, entry5->f_0)->f_24)(entry5);
        }
        cursor = R8U_P((s32) ((s8) state5));
        if (state5 == 0xffffffff)
        {
          entry5 = 0;
          cursor = R8U_P(-1);
        }
      }
      if (R8U_A(cursor) != GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_6, frame.f_4c)->f_1)
      {
        state4 = ((u8) entry4->f_10);
        goto label_2;
      }
      state4 = ((u8) entry4->f_10);
      if (state4 == '\0')
      {
        state = entry4->f_24;
      }
      else
      {
        if (entry4->f_25 == R8U_A(cursor))
          goto label_2;
        state = entry4->f_24;
      }
      if (state == R8U_A(cursor))
        goto label_2;
      offset = 0xffffffff;
      if (entry5 != 0)
      {
        handle = GT_LOAD_P(void, entry5->f_c);
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)) < R8U_A(handle))
        {
          GT_STORE_P(entry5->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)) + 1)));
        }
        else
        {
          GT_LOAD_FN(GenVfn_00466c7c_2, GT_LOAD_P(GenVt_00466c7c_ptr5, entry5->f_0)->f_28)(entry5);
          handle = GT_LOAD_P(void, entry5->f_c);
        }
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)) < R8U_A(handle))
        {
          offset = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)->f_0;
        }
        else
        {
          offset = GT_LOAD_FN(GenVfn_00466c7c_1, GT_LOAD_P(GenVt_00466c7c_ptr5, entry5->f_0)->f_24)(entry5);
        }
        state5 = offset;
        if (offset == 0xffffffff)
        {
          state5 = 0xffffffff;
          entry5 = 0;
        }
      }
      state3 = 0xffffffff;
      if (GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70) != 0)
      {
        state3 = state6;
        if (state6 == 0xffffffff)
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70)->f_8)) < R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70)->f_c)))
          {
            state3 = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70)->f_8)->f_0;
          }
          else
          {
            state3 = GT_LOAD_FN(GenVfn_00466c7c_1, GT_LOAD_P(GenVt_00466c7c_ptr4, GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70)->f_0)->f_24)(GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70));
          }
          state6 = state3;
          if (state3 == 0xffffffff)
          {
            state6 = 0xffffffff;
            GT_STORE_P(frame.f_70 , 0);
          }
        }
      }
      if (offset == 0xffffffff)
      {
        if (state3 != 0xffffffff)
          goto label_3;
        state4 = ((u8) entry4->f_10);
      }
      else
      {
        if (state3 == 0xffffffff)
        {
          label_3:
          cursor = R8U_P(-1);

          if ((entry5 != 0) && ((cursor = R8U_P((s32) ((s8) state5)), state5 == 0xffffffff)))
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
            {
              state5 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)));
            }
            else
            {
              state5 = GT_LOAD_FN(GenVfn_00466c7c_1, GT_LOAD_P(GenVt_00466c7c_ptr5, entry5->f_0)->f_24)(entry5);
            }
            cursor = R8U_P((s32) ((s8) state5));
            if (state5 == 0xffffffff)
            {
              state4 = ((u8) entry4->f_10);
              entry5 = 0;
              cursor = R8U_P(-1);
              goto label_2;
            }
          }
          state4 = ((u8) entry4->f_10);
          label_2:
          frame.f_54 = 0;

          do
          {
            if (state4 == '\0')
            {
              state = entry4->f_24;
            }
            else
            {
              word = 0;
              if (R8U_A(cursor) == entry4->f_25)
                goto label_4;
              state = entry4->f_24;
            }
            if (R8U_A(cursor) == state)
            {
              word = 0;
              goto label_4;
            }
            if (R8U_A(cursor) == (*((s8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_6, frame.f_4c)) + 4)))))
            {
              if (frame.f_54 == 0)
              {
                frame.f_54 = 1;
              }
              else
              {
                if (frame.f_50 != 10)
                  goto label_5;
                frame.f_54 = 1;
              }
            }
            else
            {
              word = 0;
              if (frame.f_54 == 0)
                goto label_4;
              label_5:
              if ((R8U_A(cursor) != (*((s8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_6, frame.f_4c)) + 2))))) && (R8U_A(cursor) != (*((s8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_6, frame.f_4c)) + 3))))))
              {
                frame.f_54 = 1;
                word = 0;
                if (frame.f_6c != 0)
                  goto label_4;
                word = 0;
                result = 8;
                frame.f_50 = 8;
                frame.f_54 = 1;
                goto label_6;
              }

              if ((frame.f_6c != 0) && (frame.f_50 != 0x10))
              {
                word = 0;
                frame.f_54 = 1;
                result = frame.f_50;
                goto label_6;
              }
              frame.f_50 = 0x10;
              frame.f_54 = 0;
            }
            offset = 0xffffffff;
            if (entry5 != 0)
            {
              handle = GT_LOAD_P(void, entry5->f_c);
              if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)) < R8U_A(handle))
              {
                GT_STORE_P(entry5->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)) + 1)));
              }
              else
              {
                GT_LOAD_FN(GenVfn_00466c7c_2, GT_LOAD_P(GenVt_00466c7c_ptr5, entry5->f_0)->f_28)(entry5);
                handle = GT_LOAD_P(void, entry5->f_c);
              }
              if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)) < R8U_A(handle))
              {
                offset = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)));
              }
              else
              {
                offset = GT_LOAD_FN(GenVfn_00466c7c_1, GT_LOAD_P(GenVt_00466c7c_ptr5, entry5->f_0)->f_24)(entry5);
              }
              state5 = offset;
              if (offset == 0xffffffff)
              {
                state5 = 0xffffffff;
                entry5 = 0;
              }
            }
            state3 = 0xffffffff;
            if (GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70) != 0)
            {
              state3 = state6;
              if (state6 == 0xffffffff)
              {
                if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70)->f_8)) < R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70)->f_c)))
                {
                  state3 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70)->f_8)));
                }
                else
                {
                  state3 = GT_LOAD_FN(GenVfn_00466c7c_1, GT_LOAD_P(GenVt_00466c7c_ptr4, GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70)->f_0)->f_24)(GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70));
                }
                state6 = state3;
                if (state3 == 0xffffffff)
                {
                  state6 = 0xffffffff;
                  GT_STORE_P(frame.f_70 , 0);
                }
              }
            }
            if (offset == 0xffffffff)
            {
              if (state3 == 0xffffffff)
              {
                state4 = ((u8) entry4->f_10);
                goto label_7;
              }
            }
            else
              if (state3 != 0xffffffff)
            {
              state4 = ((u8) entry4->f_10);
              label_7:
              word = 1;

              goto label_4;
            }
            cursor = R8U_P(-1);
            if ((entry5 != 0) && ((cursor = R8U_P((s32) ((s8) state5)), state5 == 0xffffffff)))
            {
              if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
              {
                state5 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)));
              }
              else
              {
                state5 = GT_LOAD_FN(GenVfn_00466c7c_1, GT_LOAD_P(GenVt_00466c7c_ptr5, entry5->f_0)->f_24)(entry5);
              }
              cursor = R8U_P((s32) ((s8) state5));
              if (state5 == 0xffffffff)
              {
                entry5 = 0;
                cursor = R8U_P(-1);
              }
            }
            if (frame.f_54 == 0)
              goto label_8;
            state4 = ((u8) entry4->f_10);
            frame.f_54 = 1;
          }
          while (1);
        }
        state4 = ((u8) entry4->f_10);
      }
      word = 1;
      frame.f_54 = 0;
      goto label_4;
    }
    state4 = ((u8) entry4->f_10);
  }
  frame.f_54 = 0;
  cursor = 0;
  word = 1;
  label_4:
  result = 0x16;

  if (frame.f_50 != 0x10)
  {
    result = frame.f_50;
  }
  label_6:
  GT_STORE_P(frame.f_7c , (void *) gen_arru8_005734a4);

  if (state4 != '\0')
  {
    gen_callee_46638c_00471840(&frame.f_7c, 0x20);
  }
  if (frame.f_50 == 0)
  {
    __builtin_trap();
  }
  GT_STORE_P(frame.f_68 , R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_6, frame.f_4c)) + 4));
  frame.f_60 = (0xffff / frame.f_50) & 0xffff;
  if (!word)
  {
    frame.f_5c = 0;
    frame.f_3c = gen_u8_004d7e28;
    frame.f_64 = 0;
    frame.f_58 = 0;
    if (((u8) entry4->f_10) != '\0')
      goto label_9;
    state2 = (s32) entry4->f_24;
    label_10:
    if ((R8U_A(cursor) != state2) && ((cursor = gen_callee_605ae4_00375998(GT_LOAD_P(s8, frame.f_68), cursor, result), cursor != 0)))
    {
      cursor = R8U_P((s32) R8U_A(cursor) - (s32) R8U_A(GT_LOAD_P(s8, frame.f_68)));
      if (0xf < R8U_A(cursor))
      {
        cursor = R8U_P(R8U_A(cursor) + (-6));
      }
      if (frame.f_60 < frame.f_64)
      {
        frame.f_5c = 1;
      }
      else
      {
        frame.f_58 = frame.f_58 + 1;
        offset = (frame.f_50 * frame.f_64) & 0xffff;
        frame.f_5c = frame.f_5c | ((0xffff - R8U_A(cursor)) < ((s32) offset));
        frame.f_64 = (R8U_A(cursor) + offset) & 0xffff;
      }
      do
      {
        offset = 0xffffffff;
        if (entry5 != 0)
        {
          handle = GT_LOAD_P(void, entry5->f_c);
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)) < R8U_A(handle))
          {
            GT_STORE_P(entry5->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)) + 1)));
          }
          else
          {
            GT_LOAD_FN(GenVfn_00466c7c_2, GT_LOAD_P(GenVt_00466c7c_ptr5, entry5->f_0)->f_28)(entry5);
            handle = GT_LOAD_P(void, entry5->f_c);
          }
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)) < R8U_A(handle))
          {
            offset = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)));
          }
          else
          {
            offset = GT_LOAD_FN(GenVfn_00466c7c_1, GT_LOAD_P(GenVt_00466c7c_ptr5, entry5->f_0)->f_24)(entry5);
          }
          state5 = offset;
          if (offset == 0xffffffff)
          {
            state5 = 0xffffffff;
            entry5 = 0;
          }
        }
        state3 = 0xffffffff;
        if (GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70) != 0)
        {
          if (state6 == 0xffffffff)
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70)->f_8)) < R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70)->f_c)))
            {
              state6 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70)->f_8)));
            }
            else
            {
              state6 = GT_LOAD_FN(GenVfn_00466c7c_1, GT_LOAD_P(GenVt_00466c7c_ptr4, GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70)->f_0)->f_24)(GT_LOAD_P(GenObj_rest37_00466c7c_ptr4, frame.f_70));
            }
            if (state6 == 0xffffffff)
            {
              state3 = 0xffffffff;
              GT_STORE_P(frame.f_70 , 0);
            }
            else
            {
              state3 = state6;
            }
          }
          else
          {
            state3 = state6;
          }
        }
        if (offset == 0xffffffff)
        {
          if (state3 == 0xffffffff)
            goto label_11;
        }
        else
          if (state3 != 0xffffffff)
        {
          label_11:
          word = 1;

          goto label_12;
        }
        cursor = R8U_P(-1);
        if ((entry5 != 0) && ((cursor = R8U_P((s32) ((s8) state5)), state5 == 0xffffffff)))
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
          {
            state5 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_00466c7c_3, entry5->f_8)));
          }
          else
          {
            state5 = GT_LOAD_FN(GenVfn_00466c7c_1, GT_LOAD_P(GenVt_00466c7c_ptr5, entry5->f_0)->f_24)(entry5);
          }
          cursor = R8U_P((s32) ((s8) state5));
          if (state5 == 0xffffffff)
          {
            entry5 = 0;
            cursor = R8U_P(-1);
          }
        }
        if (((u8) entry4->f_10) == '\0')
        {
          state2 = (s32) entry4->f_24;
          goto label_10;
        }
        label_9:
        if (R8U_A(cursor) != entry4->f_25)
          goto label_13;

        if (frame.f_58 == 0)
        {
          word = 0;
          *GT_LOAD_P(u32, frame.f_44) = (*GT_LOAD_P(u32, frame.f_44)) | 4;
          goto label_12;
        }
        offset = (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-0xc))))) + 1;
        handle2 = R8U_P((u8) frame.f_58);
        if (((*((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-8))))) < offset) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-4)))))))
        {
          gen_callee_46638c_00471840(&frame.f_7c, offset);
          cursor = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-0xc)))));
        }
        else
        {
          cursor = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-0xc)))));
        }
        frame.f_58 = 0;
        GT_LOAD_P(s8, frame.f_7c)[R8U_A(cursor)] = (s8) R8U_A(handle2);
        *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-4)))) = 0;
        *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-0xc)))) = offset;
        GT_LOAD_P(s8, frame.f_7c)[(s32) offset] = frame.f_3c;
      }
      while (1);
    }

    word = 0;
    goto label_12;
  }
  frame.f_58 = 0;
  frame.f_5c = 0;
  frame.f_64 = 0;
  label_12:
  if ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-0xc))))) == 0)
  {
    state6 = *GT_LOAD_P(u32, frame.f_44);
    label_14:
    if ((((state6 & 4) == 0) && (frame.f_5c == 0)) && ((frame.f_58 != 0) || ((frame.f_54 != 0) || ((*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-0xc))))) != 0))))
    {
      *GT_LOAD_P(u16, frame.f_40) = (s16) frame.f_64;
      goto label_15;
    }

  }
  else
  {
    state6 = (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-0xc))))) + 1;
    handle2 = R8U_P((u8) frame.f_58);
    if (((*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-8))))) < state6) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-4)))))))
    {
      gen_callee_46638c_00471840(&frame.f_7c, state6);
    }
    GT_LOAD_P(s8, frame.f_7c)[R8U_A(*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-0xc)))))] = (s8) R8U_A(handle2);
    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-4)))) = 0;
    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-0xc)))) = state6;
    GT_LOAD_P(s8, frame.f_7c)[(s32) state6] = gen_u8_004d7e28;
    cursor = gen_callee_6abe7f_0035c568(GT_LOAD_P(s8, entry4->f_8), entry4->f_c, &frame.f_7c);
    if (cursor != 0)
    {
      state6 = *GT_LOAD_P(u32, frame.f_44);
      goto label_14;
    }
    state6 = (*GT_LOAD_P(u32, frame.f_44)) | 4;
    *GT_LOAD_P(u32, frame.f_44) = state6;
  }

  *GT_LOAD_P(u32, frame.f_44) = state6 | 4;
  label_15:
  if (word)
  {
    *GT_LOAD_P(u32, frame.f_44) = (*GT_LOAD_P(u32, frame.f_44)) | 2;
  }

  entry = (GenObj_rest37_00466c7c_ptr2 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-0xc)));
  GT_STORE_P(frame.f_78 , entry5);
  frame.f_74 = state5;
  if ((R8U_A(entry) != R8U_A(gen_arru32_00573498)) && ((cursor = gen_callee_4bdea5_fix123e82_0035c804(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-4)), 0xffffffff), R8U_A(cursor) < 1)))
  {
    gen_callee_7dd099_00470884(entry, frame.f_80);
  }
  return (((u64) frame.f_74) << 32) | ((u32) R8U_A(GT_LOAD_P(GenObj_rest37_00466c7c_ptr5, frame.f_78)));
  label_8:
  state4 = ((u8) entry4->f_10);

  word = 0;
  goto label_4;
  label_13:
  state2 = (s32) entry4->f_24;

  goto label_10;
}
