/* GT PSP EBOOT 0x0046a08c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_0046a08c(u32 value, GenObj_t31_arg1_5bd64d *object2, GenObj_t31_arg2_344520 *object3, GenObj_t31_arg3_195453 *value4, u32 *object5, u32 *object6)
{
  GenFrame_0046a08c frame;
  s8 state;
  u8 word;
  void *cursor;
  s32 state2;
  void *handle;
  s8 state3;
  void *handle2;
  u8 *handle3;
  void *handle4;
  u32 state4;
  u32 word2;
  GenObj_t31_0046a08c_ptr2 *entry;
  GenObj_t31_0046a08c_ptr3 *entry2;
  GenObj_t31_0046a08c_ptr4 *entry3;
  void *handle5;
  GenObj_t31_0046a08c_tmp8 *entry4;
  GenObj_t31_0046a08c_ptr5 *entry5;
  u32 state5;
  void *handle6;
  void *handle7;
  u64 state6;
  (void) value;
  entry3 = GT_LOAD_P(GenObj_t31_0046a08c_ptr4, object3->f_0);
  handle7 = R8U_P(object3->f_4);
  entry2 = GT_LOAD_P(GenObj_t31_0046a08c_ptr3, object2->f_0);
  handle5 = R8U_P(object2->f_4);
  GT_STORE_P(frame.f_50 , object5);
  GT_STORE_P(frame.f_4c , object6);
  cursor = gen_callee2_003582b0(gen_arrs32_00573484);
  entry5 = (GenObj_t31_0046a08c_ptr5 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_t31_0046a08c_ptr5, value4->f_6c)->f_c + (R8U_A(cursor) * 4)));
  entry4 = GT_LOAD_P(GenObj_t31_0046a08c_tmp8, entry5->f_0);
  frame.f_3c = 0;
  GT_STORE_P(frame.f_54 , (void *) (&value4->f_6c));
  frame.f_40 = 0;
  if (entry4 == 0)
  {
    entry = gen_callee_0035e344(0x68);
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
    gen_callee_004621c4(entry, GT_LOAD_P(GenObj_t31_0046a08c_ptr5, frame.f_54));
    gen_callee3_003582f8(GT_LOAD_P(GenObj_t31_0046a08c_tmp8, GT_LOAD_P(GenObj_t31_0046a08c_ptr5, frame.f_54)->f_0), entry, cursor);
    entry4 = GT_LOAD_P(GenObj_t31_0046a08c_tmp8, entry5->f_0);
  }
  GT_STORE_P(frame.f_58 , R8U_P(R8U_A((void *) entry4) + 0x4a));
  handle6 = R8U_P(value4->f_c & 0x4a);
  state5 = 8;
  if ((R8U_A(handle6) != 0x40) && ((state5 = 0x10, R8U_A(handle6) != 8)))
  {
    state5 = 10;
  }
  GT_STORE_P(frame.f_7c , 0);
  handle = R8U_P(0xffffffff);
  if (entry2 != 0)
  {
    handle = handle5;
    GT_STORE_P(frame.f_7c , entry2);
    if (R8U_A(handle5) == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
      {
        handle = R8U_P((u32) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, entry2->f_8)->f_0);
      }
      else
      {
        handle = R8U_P(GT_LOAD_FN(GenVfn_0046a08c_1, GT_LOAD_P(GenVt_0046a08c_ptr3, entry2->f_0)->f_24)(entry2));
      }
      handle5 = handle;
      GT_STORE_P(frame.f_7c , entry2);
      if (R8U_A(handle) == 0xffffffff)
      {
        handle5 = R8U_P(0xffffffff);
        GT_STORE_P(frame.f_7c , 0);
      }
    }
  }
  GT_STORE_P(frame.f_80 , 0);
  handle2 = R8U_P(0xffffffff);
  if (entry3 != 0)
  {
    handle2 = handle7;
    GT_STORE_P(frame.f_80 , entry3);
    if (R8U_A(handle7) == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, entry3->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry3->f_c)))
      {
        handle2 = R8U_P((u32) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, entry3->f_8)->f_0);
      }
      else
      {
        handle2 = R8U_P(GT_LOAD_FN(GenVfn_0046a08c_1, GT_LOAD_P(GenVt_0046a08c_ptr4, entry3->f_0)->f_24)(entry3));
      }
      handle7 = handle2;
      GT_STORE_P(frame.f_80 , entry3);
      if (R8U_A(handle2) == 0xffffffff)
      {
        handle7 = R8U_P(0xffffffff);
        GT_STORE_P(frame.f_80 , 0);
      }
    }
  }
  if (R8U_A(handle) == 0xffffffff)
  {
    if (R8U_A(handle2) != 0xffffffff)
      goto label_1;
    state3 = ((u8) entry4->f_10);
  }
  else
  {
    if (R8U_A(handle2) == 0xffffffff)
    {
      label_1:
      cursor = R8U_P(-1);

      if ((GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c) != 0) && ((cursor = R8U_P((s32) ((s8) R8U_A(handle5))), R8U_A(handle5) == 0xffffffff)))
      {
        if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)) < R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_c)))
        {
          handle5 = R8U_P((u32) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)->f_0);
        }
        else
        {
          handle5 = R8U_P(GT_LOAD_FN(GenVfn_0046a08c_1, GT_LOAD_P(GenVt_0046a08c_ptr3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_0)->f_24)(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)));
        }
        cursor = R8U_P((s32) ((s8) R8U_A(handle5)));
        if (R8U_A(handle5) == 0xffffffff)
        {
          cursor = R8U_P(-1);
          GT_STORE_P(frame.f_7c , 0);
        }
      }
      if (R8U_A(cursor) != *((s8 *) GT_LOAD_P(void, frame.f_58) + 1))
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
      handle = R8U_P(0xffffffff);
      if (GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c) != 0)
      {
        handle3 = (void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_c);
        if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)) < R8U_A(handle3))
        {
          GT_STORE_P(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)) + 1)));
        }
        else
        {
          GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) GT_LOAD_P(GenVt_0046a08c_ptr3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_0))->f_28)(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c));
          handle3 = (void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_c);
        }
        if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)) < R8U_A(handle3))
        {
          handle = R8U_P((u32) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)->f_0);
        }
        else
        {
          handle = R8U_P(GT_LOAD_FN(GenVfn_0046a08c_1, GT_LOAD_P(GenVt_0046a08c_ptr3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_0)->f_24)(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)));
        }
        handle5 = handle;
        if (R8U_A(handle) == 0xffffffff)
        {
          handle5 = R8U_P(0xffffffff);
          GT_STORE_P(frame.f_7c , 0);
        }
      }
      handle2 = R8U_P(0xffffffff);
      if (GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80) != 0)
      {
        handle2 = handle7;
        if (R8U_A(handle7) == 0xffffffff)
        {
          if (R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80))[2]) < R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80))[3]))
          {
            handle2 = R8U_P((u32) *((u8 *) R8U_P(((u32 *) GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80))[2])));
          }
          else
          {
            handle2 = R8U_P(GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*((u32 *) GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80))))->f_24)(GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80)));
          }
          handle7 = handle2;
          if (R8U_A(handle2) == 0xffffffff)
          {
            handle7 = R8U_P(0xffffffff);
            GT_STORE_P(frame.f_80 , 0);
          }
        }
      }
      if (R8U_A(handle) == 0xffffffff)
      {
        if (R8U_A(handle2) != 0xffffffff)
          goto label_3;
        state3 = ((u8) entry4->f_10);
      }
      else
      {
        if (R8U_A(handle2) == 0xffffffff)
        {
          label_3:
          cursor = R8U_P(-1);

          if ((GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c) != 0) && ((cursor = R8U_P((s32) ((s8) R8U_A(handle5))), R8U_A(handle5) == 0xffffffff)))
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)) < R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_c)))
            {
              handle5 = R8U_P((u32) (*((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8))));
            }
            else
            {
              handle5 = R8U_P(GT_LOAD_FN(GenVfn_0046a08c_1, GT_LOAD_P(GenVt_0046a08c_ptr3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_0)->f_24)(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)));
            }
            cursor = R8U_P((s32) ((s8) R8U_A(handle5)));
            if (R8U_A(handle5) == 0xffffffff)
            {
              state3 = ((u8) entry4->f_10);
              cursor = R8U_P(-1);
              GT_STORE_P(frame.f_7c , 0);
              goto label_2;
            }
          }
          state3 = ((u8) entry4->f_10);
          label_2:
          frame.f_5c = 0;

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
            word = 0;
            if (R8U_A(cursor) == state)
              goto label_4;
            if (R8U_A(cursor) == (*((s8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, frame.f_58)) + 4)))))
            {
              if (frame.f_5c == 0)
              {
                frame.f_5c = 1;
              }
              else
              {
                if (state5 != 10)
                  goto label_5;
                frame.f_5c = 1;
              }
            }
            else
            {
              if (frame.f_5c == 0)
                goto label_4;
              label_5:
              if ((R8U_A(cursor) != (*((s8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, frame.f_58)) + 2))))) && (R8U_A(cursor) != (*((s8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, frame.f_58)) + 3))))))
              {
                frame.f_5c = 1;
                word = 0;
                if (handle6 != 0)
                  goto label_4;
                state5 = 8;
                word = 0;
                frame.f_5c = 1;
                frame.f_60 = 8;
                goto label_6;
              }

              if ((handle6 != 0) && (state5 != 0x10))
              {
                word = 0;
                frame.f_5c = 1;
                frame.f_60 = state5;
                goto label_6;
              }
              state5 = 0x10;
              frame.f_5c = 0;
            }
            handle = R8U_P(0xffffffff);
            if (GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c) != 0)
            {
              handle3 = (void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_c);
              if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)) < R8U_A(handle3))
              {
                GT_STORE_P(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)) + 1)));
              }
              else
              {
                GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) GT_LOAD_P(GenVt_0046a08c_ptr3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_0))->f_28)(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c));
                handle3 = (void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_c);
              }
              if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)) < R8U_A(handle3))
              {
                handle = R8U_P((u32) (*((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8))));
              }
              else
              {
                handle = R8U_P(GT_LOAD_FN(GenVfn_0046a08c_1, GT_LOAD_P(GenVt_0046a08c_ptr3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_0)->f_24)(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)));
              }
              handle5 = handle;
              if (R8U_A(handle) == 0xffffffff)
              {
                handle5 = R8U_P(0xffffffff);
                GT_STORE_P(frame.f_7c , 0);
              }
            }
            handle2 = R8U_P(0xffffffff);
            if (GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80) != 0)
            {
              handle2 = handle7;
              if (R8U_A(handle7) == 0xffffffff)
              {
                if (R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80))[2]) < R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80))[3]))
                {
                  handle2 = R8U_P((u32) *((u8 *) R8U_P(((u32 *) GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80))[2])));
                }
                else
                {
                  handle2 = R8U_P(GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*((u32 *) GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80))))->f_24)(GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80)));
                }
                handle7 = handle2;
                if (R8U_A(handle2) == 0xffffffff)
                {
                  handle7 = R8U_P(0xffffffff);
                  GT_STORE_P(frame.f_80 , 0);
                }
              }
            }
            if (R8U_A(handle) == 0xffffffff)
            {
              if (R8U_A(handle2) == 0xffffffff)
              {
                state3 = ((u8) entry4->f_10);
                goto label_7;
              }
            }
            else
              if (R8U_A(handle2) != 0xffffffff)
            {
              state3 = ((u8) entry4->f_10);
              label_7:
              word = 1;

              goto label_4;
            }
            cursor = R8U_P(-1);
            if ((GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c) != 0) && ((cursor = R8U_P((s32) ((s8) R8U_A(handle5))), R8U_A(handle5) == 0xffffffff)))
            {
              if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)) < R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_c)))
              {
                handle5 = R8U_P((u32) (*((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8))));
              }
              else
              {
                handle5 = R8U_P(GT_LOAD_FN(GenVfn_0046a08c_1, GT_LOAD_P(GenVt_0046a08c_ptr3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_0)->f_24)(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)));
              }
              cursor = R8U_P((s32) ((s8) R8U_A(handle5)));
              if (R8U_A(handle5) == 0xffffffff)
              {
                cursor = R8U_P(-1);
                GT_STORE_P(frame.f_7c , 0);
              }
            }
            if (frame.f_5c == 0)
              goto label_8;
            state3 = ((u8) entry4->f_10);
            frame.f_5c = 1;
          }
          while (1);
        }
        state3 = ((u8) entry4->f_10);
      }
      word = 1;
      frame.f_5c = 0;
      goto label_4;
    }
    state3 = ((u8) entry4->f_10);
  }
  frame.f_5c = 0;
  cursor = 0;
  word = 1;
  label_4:
  frame.f_60 = 0x16;

  if (state5 != 0x10)
  {
    frame.f_60 = state5;
  }
  label_6:
  GT_STORE_P(frame.f_8c , (void *) gen_arru8_005734a4);

  if (state3 != '\0')
  {
    gen_callee2_00471840(&frame.f_8c, 0x20);
  }
  state6 = gen_callee_0036c2b4(0xffffffff, 0xffffffff, state5, 0);
  GT_STORE_P(frame.f_78 , R8U_P(R8U_A((void *) GT_LOAD_P(void, frame.f_58)) + 4));
  if (!word)
  {
    frame.f_48 = R8U_A(gen_u8_004d7e28);
    frame.f_68 = 0;
    frame.f_70 = 0;
    frame.f_6c = 0;
    frame.f_64 = 0;
    if (((u8) entry4->f_10) != '\0')
      goto label_9;
    state2 = (s32) entry4->f_24;
    label_10:
    if (R8U_A(cursor) != state2)
    {
      cursor = gen_callee2_00375998(GT_LOAD_P(void, frame.f_78), cursor, frame.f_60);
      if (cursor != 0)
      {
        handle6 = R8U_P(cursor - GT_LOAD_P(void, frame.f_78));
        if (0xf < ((s32) R8U_A(handle6)))
        {
          handle6 = R8U_P(R8U_A(handle6) - 6);
        }
        if (state6 < ((((u64) frame.f_6c) << 32) | ((u32) frame.f_70)))
        {
          frame.f_68 = 1;
        }
        else
        {
          handle = R8U_P((u32) (((u64) state5) * ((u64) frame.f_70)));
          state4 = ~(((s32) R8U_A(handle6)) >> 0x1f);
          handle2 = R8U_P(((s32) ((((u64) state5) * ((u64) frame.f_70)) >> 0x20)) + (state5 * frame.f_6c));
          word2 = 0;
          if ((state4 < R8U_A(handle2)) || ((state4 == R8U_A(handle2)) && ((~R8U_A(handle6)) < R8U_A(handle))))
          {
            word2 = 1;
          }
          frame.f_70 = R8U_A(handle) + R8U_A(handle6);
          frame.f_6c = (((u32) (frame.f_70 < R8U_A(handle))) + R8U_A(handle2)) + (((s32) R8U_A(handle6)) >> 0x1f);
          frame.f_64 = frame.f_64 + 1;
          frame.f_68 = frame.f_68 | word2;
        }
        do
        {
          handle6 = R8U_P(0xffffffff);
          if (GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c) != 0)
          {
            handle3 = (void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_c);
            if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)) < R8U_A(handle3))
            {
              GT_STORE_P(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)) + 1)));
            }
            else
            {
              GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) GT_LOAD_P(GenVt_0046a08c_ptr3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_0))->f_28)(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c));
              handle3 = (void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_c);
            }
            if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)) < R8U_A(handle3))
            {
              handle6 = R8U_P((u32) (*((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8))));
            }
            else
            {
              handle6 = R8U_P(GT_LOAD_FN(GenVfn_0046a08c_1, GT_LOAD_P(GenVt_0046a08c_ptr3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_0)->f_24)(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)));
            }
            handle5 = handle6;
            if (R8U_A(handle6) == 0xffffffff)
            {
              handle5 = R8U_P(0xffffffff);
              GT_STORE_P(frame.f_7c , 0);
            }
          }
          handle = R8U_P(0xffffffff);
          if (GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80) != 0)
          {
            if (R8U_A(handle7) == 0xffffffff)
            {
              if (R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80))[2]) < R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80))[3]))
              {
                handle7 = R8U_P((u32) *((u8 *) R8U_P(((u32 *) GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80))[2])));
              }
              else
              {
                handle7 = R8U_P(GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*((u32 *) GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80))))->f_24)(GT_LOAD_P(GenObj_t31_0046a08c_ptr4, frame.f_80)));
              }
              if (R8U_A(handle7) == 0xffffffff)
              {
                handle = R8U_P(0xffffffff);
                GT_STORE_P(frame.f_80 , 0);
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
          if (R8U_A(handle6) == 0xffffffff)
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
          if ((GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c) != 0) && ((cursor = R8U_P((s32) ((s8) R8U_A(handle5))), R8U_A(handle5) == 0xffffffff)))
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8)) < R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_c)))
            {
              handle5 = R8U_P((u32) (*((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_0046a08c_3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_8))));
            }
            else
            {
              handle5 = R8U_P(GT_LOAD_FN(GenVfn_0046a08c_1, GT_LOAD_P(GenVt_0046a08c_ptr3, GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)->f_0)->f_24)(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)));
            }
            cursor = R8U_P((s32) ((s8) R8U_A(handle5)));
            if (R8U_A(handle5) == 0xffffffff)
            {
              cursor = R8U_P(-1);
              GT_STORE_P(frame.f_7c , 0);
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

          if (frame.f_64 == 0)
          {
            word = 0;
            *GT_LOAD_P(u32, frame.f_50) = (*GT_LOAD_P(u32, frame.f_50)) | 4;
            goto label_12;
          }
          handle6 = R8U_P((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-0xc))))) + 1);
          handle4 = R8U_P((u8) frame.f_64);
          if (((*((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-8))))) < R8U_A(handle6)) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-4)))))))
          {
            gen_callee3_00471840(&frame.f_8c, handle6);
            cursor = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-0xc)))));
          }
          else
          {
            cursor = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-0xc)))));
          }
          frame.f_64 = 0;
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c))[R8U_A(cursor)], (void *) handle4);
          *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-4)))) = 0;
          *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-0xc)))) = R8U_A(handle6);
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c))[R8U_A(handle6)], R8U_P(frame.f_48));
        }
        while (1);
      }
    }

    word = 0;
    goto label_12;
  }
  frame.f_64 = 0;
  frame.f_68 = 0;
  frame.f_70 = 0;
  frame.f_6c = 0;
  label_12:
  if ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-0xc))))) == 0)
  {
    handle7 = R8U_P(*GT_LOAD_P(u32, frame.f_50));
    label_14:
    if ((((R8U_A(handle7) & 4) == 0) && (frame.f_68 == 0)) && ((frame.f_64 != 0) || ((frame.f_5c != 0) || ((*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-0xc))))) != 0))))
    {
      *GT_LOAD_P(u32, frame.f_4c) = frame.f_70;
      GT_LOAD_P(u32, frame.f_4c)[1] = R8U_A(frame.f_6c);
      goto label_15;
    }

  }
  else
  {
    handle7 = R8U_P((*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-0xc))))) + 1);
    handle4 = R8U_P((u8) frame.f_64);
    if (((*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-8))))) < R8U_A(handle7)) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-4)))))))
    {
      gen_callee3_00471840(&frame.f_8c, handle7);
    }
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c))[*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-0xc))))], (void *) handle4);
    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-4)))) = 0;
    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-0xc)))) = R8U_A(handle7);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c))[R8U_A(handle7)], R8U_P(gen_u8_004d7e28));
    cursor = gen_callee_0035c568(GT_LOAD_P(s8, entry4->f_8), entry4->f_c, &frame.f_8c);
    if (cursor != 0)
    {
      handle7 = R8U_P(*GT_LOAD_P(u32, frame.f_50));
      goto label_14;
    }
    handle7 = R8U_P((*GT_LOAD_P(u32, frame.f_50)) | 4);
    *GT_LOAD_P(u32, frame.f_50) = R8U_A(handle7);
  }

  *GT_LOAD_P(u32, frame.f_50) = R8U_A(handle7) | 4;
  label_15:
  if (word)
  {
    *GT_LOAD_P(u32, frame.f_50) = (*GT_LOAD_P(u32, frame.f_50)) | 2;
  }

  entry = (GenObj_t31_0046a08c_ptr2 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-0xc)));
  GT_STORE_P(frame.f_88 , GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c));
  frame.f_84 = R8U_A(handle5);
  if (R8U_A(entry) != R8U_A(gen_arru32_00573498))
  {
    cursor = gen_callee2_0035c804(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0046a08c_ptr2, frame.f_8c)) + (-4)), 0xffffffff);
    if (R8U_A(cursor) < 1)
    {
      gen_callee_00470884(entry);
      GT_STORE_P(frame.f_7c , GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_88));
    }
    else
    {
      GT_STORE_P(frame.f_7c , GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_88));
    }
  }
  return (((u64) frame.f_84) << 32) | ((u32) R8U_A(GT_LOAD_P(GenObj_t31_0046a08c_ptr3, frame.f_7c)));
  label_8:
  state3 = ((u8) entry4->f_10);

  word = 0;
  goto label_4;
  label_13:
  state2 = (s32) entry4->f_24;

  goto label_10;
}
