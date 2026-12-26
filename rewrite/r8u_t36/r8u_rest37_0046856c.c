/* GT PSP EBOOT 0x0046856c - leaf helper */
#include "r8u_t36.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u64 r8u_rest37_0046856c(u32 value, GenObj_rest37_arg1_a0fc62 *object2, GenObj_rest37_arg2_73d725 *object3, GenObj_rest37_arg3_d216ea *value4, u32 *object5, u32 *object6)
{
  GenFrame_0046856c frame;
  s8 state;
  u8 word;
  void *cursor;
  s32 state2;
  void *handle;
  s8 state3;
  u8 *handle2;
  void *handle3;
  void *handle4;
  GenObj_rest37_0046856c_ptr2 *entry;
  void *handle5;
  GenObj_rest37_0046856c_ptr3 *entry2;
  GenObj_rest37_0046856c_ptr4 *entry3;
  void *handle6;
  GenObj_rest37_0046856c_tmp7 *entry4;
  GenObj_rest37_0046856c_ptr5 *entry5;
  void *handle7;
  (void) value;
  entry3 = GT_LOAD_P(GenObj_rest37_0046856c_ptr4, object3->f_0);
  handle7 = R8U_P(object3->f_4);
  entry2 = GT_LOAD_P(GenObj_rest37_0046856c_ptr3, object2->f_0);
  handle6 = R8U_P(object2->f_4);
  GT_STORE_P(frame.f_48 , object5);
  GT_STORE_P(frame.f_44 , object6);
  cursor = gen_callee_48dab9_003582b0(gen_arrs32_00573484);
  entry5 = (GenObj_rest37_0046856c_ptr5 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_1, value4->f_6c)->f_c + (R8U_A(cursor) * 4)));
  entry4 = GT_LOAD_P(GenVt_0046856c_ptr5, entry5->f_0);
  frame.f_34 = 0;
  GT_STORE_P(frame.f_4c , (void *) (&value4->f_6c));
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
    gen_callee_40a043_004621c4(entry, GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_2, frame.f_4c));
    gen_callee_5acde2_003582f8(GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_2, frame.f_4c)->f_0, entry, cursor);
    entry4 = GT_LOAD_P(GenVt_0046856c_ptr5, entry5->f_0);
  }
  GT_STORE_P(frame.f_50 , R8U_P(R8U_A((void *) entry4) + 0x4a));
  frame.f_6c = value4->f_c & 0x4a;
  frame.f_54 = 8;
  if ((frame.f_6c != 0x40) && ((frame.f_54 = 0x10, frame.f_6c != 8)))
  {
    frame.f_54 = 10;
  }
  handle5 = R8U_P(0xffffffff);
  entry5 = 0;
  if (entry2 != 0)
  {
    handle5 = handle6;
    entry5 = (void *) entry2;
    if (R8U_A(handle6) == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
      {
        handle5 = R8U_P((u32) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry2->f_8)->f_0);
      }
      else
      {
        handle5 = R8U_P(GT_LOAD_FN(GenVfn_0046856c_1, GT_LOAD_P(GenVt_0046856c_ptr3, entry2->f_0)->f_24)(entry2));
      }
      handle6 = handle5;
      if (R8U_A(handle5) == 0xffffffff)
      {
        handle6 = R8U_P(0xffffffff);
        entry5 = 0;
      }
    }
  }
  GT_STORE_P(frame.f_70 , 0);
  handle4 = R8U_P(0xffffffff);
  if (entry3 != 0)
  {
    handle4 = handle7;
    GT_STORE_P(frame.f_70 , (void *) entry3);
    if (R8U_A(handle7) == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry3->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry3->f_c)))
      {
        handle4 = R8U_P((u32) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry3->f_8)->f_0);
      }
      else
      {
        handle4 = R8U_P(GT_LOAD_FN(GenVfn_0046856c_1, GT_LOAD_P(GenVt_0046856c_ptr4, entry3->f_0)->f_24)(entry3));
      }
      handle7 = handle4;
      GT_STORE_P(frame.f_70 , (void *) entry3);
      if (R8U_A(handle4) == 0xffffffff)
      {
        handle7 = R8U_P(0xffffffff);
        GT_STORE_P(frame.f_70 , 0);
      }
    }
  }
  if (R8U_A(handle5) == 0xffffffff)
  {
    if (R8U_A(handle4) != 0xffffffff)
      goto label_1;
    state3 = ((u8) entry4->f_10);
  }
  else
  {
    if (R8U_A(handle4) == 0xffffffff)
    {
      label_1:
      cursor = R8U_P(-1);

      if ((entry5 != 0) && ((cursor = R8U_P((s32) ((s8) R8U_A(handle6))), R8U_A(handle6) == 0xffffffff)))
      {
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
        {
          handle6 = R8U_P((u32) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)->f_0);
        }
        else
        {
          handle6 = R8U_P(GT_LOAD_FN(GenVfn_0046856c_1, GT_LOAD_P(GenVt_0046856c_ptr5, entry5->f_0)->f_24)(entry5));
        }
        cursor = R8U_P((s32) ((s8) R8U_A(handle6)));
        if (R8U_A(handle6) == 0xffffffff)
        {
          entry5 = 0;
          cursor = R8U_P(-1);
        }
      }
      if (R8U_A(cursor) != GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_6, frame.f_50)->f_1)
      {
        state3 = ((u8) entry4->f_10);
        goto label_2;
      }
      state3 = ((u8) entry4->f_10);
      if (state3 == '\0')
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
      handle5 = R8U_P(0xffffffff);
      if (entry5 != 0)
      {
        handle2 = GT_LOAD_P(void, entry5->f_c);
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)) < R8U_A(handle2))
        {
          GT_STORE_P(entry5->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)) + 1)));
        }
        else
        {
          GT_LOAD_FN(GenVfn_0046856c_2, GT_LOAD_P(GenVt_0046856c_ptr5, entry5->f_0)->f_28)(entry5);
          handle2 = GT_LOAD_P(void, entry5->f_c);
        }
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)) < R8U_A(handle2))
        {
          handle5 = R8U_P((u32) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)->f_0);
        }
        else
        {
          handle5 = R8U_P(GT_LOAD_FN(GenVfn_0046856c_1, GT_LOAD_P(GenVt_0046856c_ptr5, entry5->f_0)->f_24)(entry5));
        }
        handle6 = handle5;
        if (R8U_A(handle5) == 0xffffffff)
        {
          handle6 = R8U_P(0xffffffff);
          entry5 = 0;
        }
      }
      handle4 = R8U_P(0xffffffff);
      if (GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70) != 0)
      {
        handle4 = handle7;
        if (R8U_A(handle7) == 0xffffffff)
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)->f_8)) < R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)->f_c)))
          {
            handle4 = R8U_P((u32) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)->f_8)->f_0);
          }
          else
          {
            handle4 = R8U_P(GT_LOAD_FN(GenVfn_0046856c_1, GT_LOAD_P(GenVt_0046856c_ptr4, GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)->f_0)->f_24)(GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)));
          }
          handle7 = handle4;
          if (R8U_A(handle4) == 0xffffffff)
          {
            handle7 = R8U_P(0xffffffff);
            GT_STORE_P(frame.f_70 , 0);
          }
        }
      }
      if (R8U_A(handle5) == 0xffffffff)
      {
        if (R8U_A(handle4) != 0xffffffff)
          goto label_3;
        state3 = ((u8) entry4->f_10);
      }
      else
      {
        if (R8U_A(handle4) == 0xffffffff)
        {
          label_3:
          cursor = R8U_P(-1);

          if ((entry5 != 0) && ((cursor = R8U_P((s32) ((s8) R8U_A(handle6))), R8U_A(handle6) == 0xffffffff)))
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
            {
              handle6 = R8U_P((u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8))));
            }
            else
            {
              handle6 = R8U_P(GT_LOAD_FN(GenVfn_0046856c_1, GT_LOAD_P(GenVt_0046856c_ptr5, entry5->f_0)->f_24)(entry5));
            }
            cursor = R8U_P((s32) ((s8) R8U_A(handle6)));
            if (R8U_A(handle6) == 0xffffffff)
            {
              state3 = ((u8) entry4->f_10);
              entry5 = 0;
              cursor = R8U_P(-1);
              goto label_2;
            }
          }
          state3 = ((u8) entry4->f_10);
          label_2:
          frame.f_58 = 0;

          do
          {
            if (state3 == '\0')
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
            if (R8U_A(cursor) == (*((s8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_6, frame.f_50)) + 4)))))
            {
              if (frame.f_58 == 0)
              {
                frame.f_58 = 1;
              }
              else
              {
                if (frame.f_54 != 10)
                  goto label_5;
                frame.f_58 = 1;
              }
            }
            else
            {
              word = 0;
              if (frame.f_58 == 0)
                goto label_4;
              label_5:
              if ((R8U_A(cursor) != (*((s8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_6, frame.f_50)) + 2))))) && (R8U_A(cursor) != (*((s8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_6, frame.f_50)) + 3))))))
              {
                frame.f_58 = 1;
                word = 0;
                if (frame.f_6c != 0)
                  goto label_4;
                word = 0;
                handle5 = R8U_P(8);
                frame.f_54 = 8;
                frame.f_58 = 1;
                goto label_6;
              }

              if ((frame.f_6c != 0) && (frame.f_54 != 0x10))
              {
                word = 0;
                frame.f_58 = 1;
                handle5 = R8U_P(frame.f_54);
                goto label_6;
              }
              frame.f_54 = 0x10;
              frame.f_58 = 0;
            }
            handle5 = R8U_P(0xffffffff);
            if (entry5 != 0)
            {
              handle2 = GT_LOAD_P(void, entry5->f_c);
              if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)) < R8U_A(handle2))
              {
                GT_STORE_P(entry5->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)) + 1)));
              }
              else
              {
                GT_LOAD_FN(GenVfn_0046856c_2, GT_LOAD_P(GenVt_0046856c_ptr5, entry5->f_0)->f_28)(entry5);
                handle2 = GT_LOAD_P(void, entry5->f_c);
              }
              if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)) < R8U_A(handle2))
              {
                handle5 = R8U_P((u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8))));
              }
              else
              {
                handle5 = R8U_P(GT_LOAD_FN(GenVfn_0046856c_1, GT_LOAD_P(GenVt_0046856c_ptr5, entry5->f_0)->f_24)(entry5));
              }
              handle6 = handle5;
              if (R8U_A(handle5) == 0xffffffff)
              {
                handle6 = R8U_P(0xffffffff);
                entry5 = 0;
              }
            }
            handle4 = R8U_P(0xffffffff);
            if (GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70) != 0)
            {
              handle4 = handle7;
              if (R8U_A(handle7) == 0xffffffff)
              {
                if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)->f_8)) < R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)->f_c)))
                {
                  handle4 = R8U_P((u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)->f_8))));
                }
                else
                {
                  handle4 = R8U_P(GT_LOAD_FN(GenVfn_0046856c_1, GT_LOAD_P(GenVt_0046856c_ptr4, GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)->f_0)->f_24)(GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)));
                }
                handle7 = handle4;
                if (R8U_A(handle4) == 0xffffffff)
                {
                  handle7 = R8U_P(0xffffffff);
                  GT_STORE_P(frame.f_70 , 0);
                }
              }
            }
            if (R8U_A(handle5) == 0xffffffff)
            {
              if (R8U_A(handle4) == 0xffffffff)
              {
                state3 = ((u8) entry4->f_10);
                goto label_7;
              }
            }
            else
              if (R8U_A(handle4) != 0xffffffff)
            {
              state3 = ((u8) entry4->f_10);
              label_7:
              word = 1;

              goto label_4;
            }
            cursor = R8U_P(-1);
            if ((entry5 != 0) && ((cursor = R8U_P((s32) ((s8) R8U_A(handle6))), R8U_A(handle6) == 0xffffffff)))
            {
              if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
              {
                handle6 = R8U_P((u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8))));
              }
              else
              {
                handle6 = R8U_P(GT_LOAD_FN(GenVfn_0046856c_1, GT_LOAD_P(GenVt_0046856c_ptr5, entry5->f_0)->f_24)(entry5));
              }
              cursor = R8U_P((s32) ((s8) R8U_A(handle6)));
              if (R8U_A(handle6) == 0xffffffff)
              {
                entry5 = 0;
                cursor = R8U_P(-1);
              }
            }
            if (frame.f_58 == 0)
              goto label_8;
            state3 = ((u8) entry4->f_10);
            frame.f_58 = 1;
          }
          while (1);
        }
        state3 = ((u8) entry4->f_10);
      }
      word = 1;
      frame.f_58 = 0;
      goto label_4;
    }
    state3 = ((u8) entry4->f_10);
  }
  frame.f_58 = 0;
  cursor = 0;
  word = 1;
  label_4:
  handle5 = R8U_P(0x16);

  if (frame.f_54 != 0x10)
  {
    handle5 = R8U_P(frame.f_54);
  }
  label_6:
  GT_STORE_P(frame.f_7c , (void *) gen_arru8_005734a4);

  if (state3 != '\0')
  {
    gen_callee_46638c_00471840(&frame.f_7c, 0x20);
  }
  frame.f_40 = 0xffffffff / frame.f_54;
  if (frame.f_54 == 0)
  {
    __builtin_trap();
  }
  GT_STORE_P(frame.f_68 , R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_6, frame.f_50)) + 4));
  if (!word)
  {
    frame.f_60 = 0;
    frame.f_3c = gen_u8_004d7e28;
    frame.f_64 = 0;
    frame.f_5c = 0;
    if (((u8) entry4->f_10) != '\0')
      goto label_9;
    state2 = (s32) entry4->f_24;
    label_10:
    if ((R8U_A(cursor) != state2) && ((cursor = gen_callee_53c717_00375998(GT_LOAD_P(s8, frame.f_68), cursor, handle5), cursor != 0)))
    {
      handle4 = R8U_P((s32) R8U_A(cursor) - (s32) R8U_A(GT_LOAD_P(s8, frame.f_68)));
      if (0xf < ((s32) R8U_A(handle4)))
      {
        handle4 = R8U_P(R8U_A(handle4) - 6);
      }
      if (frame.f_40 < frame.f_64)
      {
        frame.f_60 = 1;
      }
      else
      {
        frame.f_5c = frame.f_5c + 1;
        frame.f_60 = frame.f_60 | ((~R8U_A(handle4)) < (frame.f_54 * frame.f_64));
        frame.f_64 = (frame.f_54 * frame.f_64) + R8U_A(handle4);
      }
      do
      {
        handle4 = R8U_P(0xffffffff);
        if (entry5 != 0)
        {
          handle2 = GT_LOAD_P(void, entry5->f_c);
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)) < R8U_A(handle2))
          {
            GT_STORE_P(entry5->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)) + 1)));
          }
          else
          {
            GT_LOAD_FN(GenVfn_0046856c_2, GT_LOAD_P(GenVt_0046856c_ptr5, entry5->f_0)->f_28)(entry5);
            handle2 = GT_LOAD_P(void, entry5->f_c);
          }
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)) < R8U_A(handle2))
          {
            handle4 = R8U_P((u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8))));
          }
          else
          {
            handle4 = R8U_P(GT_LOAD_FN(GenVfn_0046856c_1, GT_LOAD_P(GenVt_0046856c_ptr5, entry5->f_0)->f_24)(entry5));
          }
          handle6 = handle4;
          if (R8U_A(handle4) == 0xffffffff)
          {
            handle6 = R8U_P(0xffffffff);
            entry5 = 0;
          }
        }
        handle = R8U_P(0xffffffff);
        if (GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70) != 0)
        {
          if (R8U_A(handle7) == 0xffffffff)
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)->f_8)) < R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)->f_c)))
            {
              handle7 = R8U_P((u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)->f_8))));
            }
            else
            {
              handle7 = R8U_P(GT_LOAD_FN(GenVfn_0046856c_1, GT_LOAD_P(GenVt_0046856c_ptr4, GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)->f_0)->f_24)(GT_LOAD_P(GenObj_rest37_0046856c_ptr4, frame.f_70)));
            }
            if (R8U_A(handle7) == 0xffffffff)
            {
              handle = R8U_P(0xffffffff);
              GT_STORE_P(frame.f_70 , 0);
            }
            else
            {
              handle = handle7;
            }
          }
          else
          {
            handle = handle7;
          }
        }
        if (R8U_A(handle4) == 0xffffffff)
        {
          if (R8U_A(handle) == 0xffffffff)
            goto label_11;
        }
        else
          if (R8U_A(handle) != 0xffffffff)
        {
          label_11:
          word = 1;

          goto label_12;
        }
        cursor = R8U_P(-1);
        if ((entry5 != 0) && ((cursor = R8U_P((s32) ((s8) R8U_A(handle6))), R8U_A(handle6) == 0xffffffff)))
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
          {
            handle6 = R8U_P((u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0046856c_3, entry5->f_8))));
          }
          else
          {
            handle6 = R8U_P(GT_LOAD_FN(GenVfn_0046856c_1, GT_LOAD_P(GenVt_0046856c_ptr5, entry5->f_0)->f_24)(entry5));
          }
          cursor = R8U_P((s32) ((s8) R8U_A(handle6)));
          if (R8U_A(handle6) == 0xffffffff)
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

        if (frame.f_5c == 0)
        {
          word = 0;
          *GT_LOAD_P(u32, frame.f_48) = (*GT_LOAD_P(u32, frame.f_48)) | 4;
          goto label_12;
        }
        handle4 = R8U_P((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-0xc))))) + 1);
        handle3 = R8U_P((u8) frame.f_5c);
        if (((*((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-8))))) < R8U_A(handle4)) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-4)))))))
        {
          gen_callee_82a27e_00471840(&frame.f_7c, handle4);
          cursor = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-0xc)))));
        }
        else
        {
          cursor = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-0xc)))));
        }
        frame.f_5c = 0;
        GT_LOAD_P(s8, frame.f_7c)[R8U_A(cursor)] = (s8) R8U_A(handle3);
        *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-4)))) = 0;
        *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-0xc)))) = R8U_A(handle4);
        GT_LOAD_P(s8, frame.f_7c)[R8U_A(handle4)] = R8U_P(frame.f_3c);
      }
      while (1);
    }

    word = 0;
    goto label_12;
  }
  frame.f_5c = 0;
  frame.f_60 = 0;
  frame.f_64 = 0;
  label_12:
  if ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_7c)) + (-0xc))))) == 0)
  {
    handle7 = R8U_P(*GT_LOAD_P(u32, frame.f_48));
    label_14:
    if ((((R8U_A(handle7) & 4) == 0) && (frame.f_60 == 0)) && ((frame.f_5c != 0) || ((frame.f_58 != 0) || ((*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-0xc))))) != 0))))
    {
      *GT_LOAD_P(u32, frame.f_44) = frame.f_64;
      goto label_15;
    }

  }
  else
  {
    handle7 = R8U_P((*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-0xc))))) + 1);
    handle3 = R8U_P((u8) frame.f_5c);
    if (((*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-8))))) < R8U_A(handle7)) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-4)))))))
    {
      gen_callee_82a27e_00471840(&frame.f_7c, handle7);
    }
    GT_LOAD_P(s8, frame.f_7c)[*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-0xc))))] = (s8) R8U_A(handle3);
    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-4)))) = 0;
    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-0xc)))) = R8U_A(handle7);
    GT_LOAD_P(s8, frame.f_7c)[R8U_A(handle7)] = gen_u8_004d7e28;
    cursor = gen_callee_6abe7f_0035c568(GT_LOAD_P(s8, entry4->f_8), entry4->f_c, &frame.f_7c);
    if (cursor != 0)
    {
      handle7 = R8U_P(*GT_LOAD_P(u32, frame.f_48));
      goto label_14;
    }
    handle7 = R8U_P((*GT_LOAD_P(u32, frame.f_48)) | 4);
    *GT_LOAD_P(u32, frame.f_48) = R8U_A(handle7);
  }

  *GT_LOAD_P(u32, frame.f_48) = R8U_A(handle7) | 4;
  label_15:
  if (word)
  {
    *GT_LOAD_P(u32, frame.f_48) = (*GT_LOAD_P(u32, frame.f_48)) | 2;
  }

  entry = (GenObj_rest37_0046856c_ptr2 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-0xc)));
  GT_STORE_P(frame.f_78 , entry5);
  frame.f_74 = R8U_A(handle6);
  if ((R8U_A(entry) != R8U_A(gen_arru32_00573498)) && ((cursor = gen_callee_4bdea5_fix123e82_0035c804(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_7c)) + (-4)), 0xffffffff), R8U_A(cursor) < 1)))
  {
    gen_callee_7dd099_00470884(entry, frame.f_80);
  }
  return (((u64) frame.f_74) << 32) | ((u32) R8U_A(GT_LOAD_P(GenObj_rest37_0046856c_ptr5, frame.f_78)));
  label_8:
  state3 = ((u8) entry4->f_10);

  word = 0;
  goto label_4;
  label_13:
  state2 = (s32) entry4->f_24;

  goto label_10;
}
