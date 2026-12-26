/* GT PSP EBOOT 0x004659fc - leaf helper */
#include "r8u_t36.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u64 r8u_rest37_004659fc(u32 value, GenObj_rest37_arg1_3116cb *object2, GenObj_rest37_arg2_f4a849 *object3, GenObj_rest37_arg3_18ecd7 *value4, u32 *object5, u32 *object6)
{
  GenFrame_004659fc frame;
  s8 state;
  u8 word;
  void *handle;
  s32 state2;
  s8 state3;
  u32 state4;
  u8 *handle2;
  void *handle3;
  GenObj_rest37_004659fc_ptr2 *entry;
  u32 state5;
  GenObj_rest37_004659fc_ptr3 *entry2;
  GenObj_rest37_004659fc_ptr4 *entry3;
  u32 state6;
  GenObj_rest37_004659fc_tmp6 *entry4;
  GenObj_rest37_004659fc_ptr5 *entry5;
  u32 state7;
  u32 state8;
  (void) value;
  entry3 = GT_LOAD_P(GenObj_rest37_004659fc_ptr4, object3->f_0);
  state7 = object3->f_4;
  entry2 = GT_LOAD_P(GenObj_rest37_004659fc_ptr3, object2->f_0);
  state6 = object2->f_4;
  GT_STORE_P(frame.f_54 , object5);
  GT_STORE_P(frame.f_50 , object6);
  handle = gen_callee_48dab9_003582b0(gen_arrs32_00573484);
  entry5 = (GenObj_rest37_004659fc_ptr5 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_1, value4->f_6c)->f_c + (R8U_A(handle) * 4)));
  entry4 = GT_LOAD_P(GenVt_004659fc_ptr5, entry5->f_0);
  frame.f_3c = 0;
  GT_STORE_P(frame.f_58 , (void *) (&value4->f_6c));
  frame.f_40 = 0;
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
    gen_callee_40a043_004621c4(entry, GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_2, frame.f_58));
    gen_callee_5acde2_003582f8(GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_2, frame.f_58)->f_0, entry, handle);
    entry4 = GT_LOAD_P(GenVt_004659fc_ptr5, entry5->f_0);
  }
  GT_STORE_P(frame.f_5c , (void *) ((s8 *) R8U_P(R8U_P(R8U_A((void *) entry4) + 0x4a))));
  state8 = value4->f_c & 0x4a;
  frame.f_60 = 8;
  if ((state8 != 0x40) && ((frame.f_60 = 0x10, state8 != 8)))
  {
    frame.f_60 = 10;
  }
  state5 = 0xffffffff;
  entry5 = 0;
  if (entry2 != 0)
  {
    state5 = state6;
    entry5 = (void *) entry2;
    if (state6 == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
      {
        state5 = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry2->f_8)->f_0;
      }
      else
      {
        state5 = GT_LOAD_FN(GenVfn_004659fc_1, GT_LOAD_P(GenVt_004659fc_ptr3, entry2->f_0)->f_24)(entry2);
      }
      state6 = state5;
      if (state5 == 0xffffffff)
      {
        state6 = 0xffffffff;
        entry5 = 0;
      }
    }
  }
  GT_STORE_P(frame.f_80 , 0);
  state4 = 0xffffffff;
  if (entry3 != 0)
  {
    state4 = state7;
    GT_STORE_P(frame.f_80 , (void *) entry3);
    if (state7 == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry3->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry3->f_c)))
      {
        state4 = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry3->f_8)->f_0;
      }
      else
      {
        state4 = GT_LOAD_FN(GenVfn_004659fc_1, GT_LOAD_P(GenVt_004659fc_ptr4, entry3->f_0)->f_24)(entry3);
      }
      state7 = state4;
      GT_STORE_P(frame.f_80 , (void *) entry3);
      if (state4 == 0xffffffff)
      {
        state7 = 0xffffffff;
        GT_STORE_P(frame.f_80 , 0);
      }
    }
  }
  if (state5 == 0xffffffff)
  {
    if (state4 != 0xffffffff)
      goto label_1;
    state3 = ((u8) entry4->f_10);
  }
  else
  {
    if (state4 == 0xffffffff)
    {
      label_1:
      handle = R8U_P(-1);

      if ((entry5 != 0) && ((handle = R8U_P((s32) ((s8) state6)), state6 == 0xffffffff)))
      {
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
        {
          state6 = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)->f_0;
        }
        else
        {
          state6 = GT_LOAD_FN(GenVfn_004659fc_1, GT_LOAD_P(GenVt_004659fc_ptr5, entry5->f_0)->f_24)(entry5);
        }
        handle = R8U_P((s32) ((s8) state6));
        if (state6 == 0xffffffff)
        {
          entry5 = 0;
          handle = R8U_P(-1);
        }
      }
      frame.f_64 = (u32) (GT_LOAD_P(s8, frame.f_5c)[0] == R8U_A(handle));
      if (frame.f_64 == 0)
      {
        state3 = ((u8) entry4->f_10);
        if (R8U_A(handle) == R8U_A(GT_LOAD_P(s8, frame.f_5c)[1]))
          goto label_2;
        frame.f_64 = 0;
      }
      else
      {
        state3 = ((u8) entry4->f_10);
        label_2:
        if (state3 == '\0')
        {
          if (R8U_A(handle) != entry4->f_24)
            goto label_3;
        }
        else
          if (R8U_A(handle) != entry4->f_25)
        {
          if (R8U_A(handle) == entry4->f_24)
          {
            frame.f_68 = 0;
            goto label_4;
          }
          label_3:
          state5 = 0xffffffff;

          if (entry5 != 0)
          {
            handle2 = GT_LOAD_P(void, entry5->f_c);
            if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)) < R8U_A(handle2))
            {
              GT_STORE_P(entry5->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)) + 1)));
            }
            else
            {
              GT_LOAD_FN(GenVfn_004659fc_2, GT_LOAD_P(GenVt_004659fc_ptr5, entry5->f_0)->f_28)(entry5);
              handle2 = GT_LOAD_P(void, entry5->f_c);
            }
            if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)) < R8U_A(handle2))
            {
              state5 = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)->f_0;
            }
            else
            {
              state5 = GT_LOAD_FN(GenVfn_004659fc_1, GT_LOAD_P(GenVt_004659fc_ptr5, entry5->f_0)->f_24)(entry5);
            }
            state6 = state5;
            if (state5 == 0xffffffff)
            {
              state6 = 0xffffffff;
              entry5 = 0;
            }
          }
          state4 = 0xffffffff;
          if (GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80) != 0)
          {
            state4 = state7;
            if (state7 == 0xffffffff)
            {
              if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80)->f_8)) < R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80)->f_c)))
              {
                state4 = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80)->f_8)->f_0;
              }
              else
              {
                state4 = GT_LOAD_FN(GenVfn_004659fc_1, GT_LOAD_P(GenVt_004659fc_ptr3, GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80)->f_0)->f_24)(GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80));
              }
              state7 = state4;
              if (state4 == 0xffffffff)
              {
                state7 = 0xffffffff;
                GT_STORE_P(frame.f_80 , 0);
              }
            }
          }
          if (state5 == 0xffffffff)
          {
            if (state4 != 0xffffffff)
              goto label_5;
            state3 = ((u8) entry4->f_10);
          }
          else
          {
            if (state4 == 0xffffffff)
            {
              label_5:
              handle = R8U_P(-1);

              if ((entry5 != 0) && ((handle = R8U_P((s32) ((s8) state6)), state6 == 0xffffffff)))
              {
                if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
                {
                  state6 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)));
                }
                else
                {
                  state6 = GT_LOAD_FN(GenVfn_004659fc_1, GT_LOAD_P(GenVt_004659fc_ptr5, entry5->f_0)->f_24)(entry5);
                }
                handle = R8U_P((s32) ((s8) state6));
                if (state6 == 0xffffffff)
                {
                  state3 = ((u8) entry4->f_10);
                  entry5 = 0;
                  handle = R8U_P(-1);
                  goto label_6;
                }
              }
              state3 = ((u8) entry4->f_10);
              goto label_6;
            }
            state3 = ((u8) entry4->f_10);
          }
          word = 1;
          frame.f_68 = 0;
          goto label_7;
        }

      }
      label_6:
      frame.f_68 = 0;

      label_4:
      do
      {
        if (state3 == '\0')
        {
          state = entry4->f_24;
        }
        else
        {
          word = 0;
          if (R8U_A(handle) == entry4->f_25)
            goto label_7;
          state = entry4->f_24;
        }
        if (R8U_A(handle) == state)
        {
          word = 0;
          goto label_7;
        }
        if (R8U_A(handle) == R8U_A(GT_LOAD_P(s8, frame.f_5c)[4]))
        {
          if ((frame.f_68 != 0) && (frame.f_60 != 10))
            goto label_8;
          frame.f_68 = 1;
        }
        else
        {
          word = 0;
          if (frame.f_68 == 0)
            goto label_7;
          label_8:
          if ((R8U_A(handle) != R8U_A(GT_LOAD_P(s8, frame.f_5c)[2])) && (R8U_A(handle) != R8U_A(GT_LOAD_P(s8, frame.f_5c)[3])))
          {
            frame.f_68 = 1;
            word = 0;
            if (state8 != 0)
              goto label_7;
            word = 0;
            frame.f_60 = 8;
            frame.f_68 = 1;
            state8 = 8;
            goto label_9;
          }

          if ((state8 != 0) && (frame.f_60 != 0x10))
          {
            word = 0;
            frame.f_68 = 1;
            state8 = frame.f_60;
            goto label_9;
          }
          frame.f_60 = 0x10;
          frame.f_68 = 0;
        }
        state5 = 0xffffffff;
        if (entry5 != 0)
        {
          handle2 = GT_LOAD_P(void, entry5->f_c);
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)) < R8U_A(handle2))
          {
            GT_STORE_P(entry5->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)) + 1)));
          }
          else
          {
            GT_LOAD_FN(GenVfn_004659fc_2, GT_LOAD_P(GenVt_004659fc_ptr5, entry5->f_0)->f_28)(entry5);
            handle2 = GT_LOAD_P(void, entry5->f_c);
          }
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)) < R8U_A(handle2))
          {
            state5 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)));
          }
          else
          {
            state5 = GT_LOAD_FN(GenVfn_004659fc_1, GT_LOAD_P(GenVt_004659fc_ptr5, entry5->f_0)->f_24)(entry5);
          }
          state6 = state5;
          if (state5 == 0xffffffff)
          {
            state6 = 0xffffffff;
            entry5 = 0;
          }
        }
        state4 = 0xffffffff;
        if (GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80) != 0)
        {
          state4 = state7;
          if (state7 == 0xffffffff)
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80)->f_8)) < R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80)->f_c)))
            {
              state4 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80)->f_8)));
            }
            else
            {
              state4 = GT_LOAD_FN(GenVfn_004659fc_1, GT_LOAD_P(GenVt_004659fc_ptr3, GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80)->f_0)->f_24)(GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80));
            }
            state7 = state4;
            if (state4 == 0xffffffff)
            {
              state7 = 0xffffffff;
              GT_STORE_P(frame.f_80 , 0);
            }
          }
        }
        if (state5 == 0xffffffff)
        {
          if (state4 == 0xffffffff)
          {
            state3 = ((u8) entry4->f_10);
            goto label_10;
          }
        }
        else
          if (state4 != 0xffffffff)
        {
          state3 = ((u8) entry4->f_10);
          label_10:
          word = 1;

          goto label_7;
        }
        handle = R8U_P(-1);
        if ((entry5 != 0) && ((handle = R8U_P((s32) ((s8) state6)), state6 == 0xffffffff)))
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
          {
            state6 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)));
          }
          else
          {
            state6 = GT_LOAD_FN(GenVfn_004659fc_1, GT_LOAD_P(GenVt_004659fc_ptr5, entry5->f_0)->f_24)(entry5);
          }
          handle = R8U_P((s32) ((s8) state6));
          if (state6 == 0xffffffff)
          {
            entry5 = 0;
            handle = R8U_P(-1);
          }
        }
        if (frame.f_68 == 0)
          goto label_11;
        state3 = ((u8) entry4->f_10);
        frame.f_68 = 1;
      }
      while (1);

    }
    state3 = ((u8) entry4->f_10);
  }
  frame.f_68 = 0;
  handle = 0;
  word = 1;
  frame.f_64 = 0;
  label_7:
  state8 = 0x16;

  if (frame.f_60 != 0x10)
  {
    state8 = frame.f_60;
  }
  label_9:
  GT_STORE_P(frame.f_8c , (void *) gen_arru8_005734a4);

  if (state3 != '\0')
  {
    gen_callee_46638c_00471840(&frame.f_8c, 0x20);
  }
  frame.f_74 = 0x80000000;
  if (frame.f_64 == 0)
  {
    frame.f_74 = 0x7fffffff;
  }
  frame.f_4c = frame.f_74 / frame.f_60;
  if (frame.f_60 == 0)
  {
    __builtin_trap();
  }
  GT_STORE_P(frame.f_7c , R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_5c)) + 4));
  if (!word)
  {
    frame.f_78 = 0;
    frame.f_48 = R8U_A(gen_u8_004d7e28);
    frame.f_6c = 0;
    frame.f_70 = 0;
    if (((u8) entry4->f_10) != '\0')
      goto label_12;
    state2 = (s32) entry4->f_24;
    label_13:
    if ((R8U_A(handle) != state2) && ((handle = gen_callee_605ae4_00375998(GT_LOAD_P(s8, frame.f_7c), handle, state8), handle != 0)))
    {
      handle = R8U_P(R8U_A(handle) - ((s32) R8U_A(GT_LOAD_P(s8, frame.f_7c))));
      if (0xf < R8U_A(handle))
      {
        handle = R8U_P(R8U_A(handle) + (-6));
      }
      if (frame.f_4c < frame.f_78)
      {
        frame.f_70 = 1;
      }
      else
      {
        frame.f_6c = frame.f_6c + 1;
        frame.f_70 = frame.f_70 | ((frame.f_74 - R8U_A(handle)) < (frame.f_60 * frame.f_78));
        frame.f_78 = (frame.f_60 * frame.f_78) + R8U_A(handle);
      }
      do
      {
        state5 = 0xffffffff;
        if (entry5 != 0)
        {
          handle2 = GT_LOAD_P(void, entry5->f_c);
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)) < R8U_A(handle2))
          {
            GT_STORE_P(entry5->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)) + 1)));
          }
          else
          {
            GT_LOAD_FN(GenVfn_004659fc_2, GT_LOAD_P(GenVt_004659fc_ptr5, entry5->f_0)->f_28)(entry5);
            handle2 = GT_LOAD_P(void, entry5->f_c);
          }
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)) < R8U_A(handle2))
          {
            state5 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)));
          }
          else
          {
            state5 = GT_LOAD_FN(GenVfn_004659fc_1, GT_LOAD_P(GenVt_004659fc_ptr5, entry5->f_0)->f_24)(entry5);
          }
          state6 = state5;
          if (state5 == 0xffffffff)
          {
            state6 = 0xffffffff;
            entry5 = 0;
          }
        }
        state4 = 0xffffffff;
        if (GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80) != 0)
        {
          if (state7 == 0xffffffff)
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80)->f_8)) < R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80)->f_c)))
            {
              state7 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80)->f_8)));
            }
            else
            {
              state7 = GT_LOAD_FN(GenVfn_004659fc_1, GT_LOAD_P(GenVt_004659fc_ptr3, GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80)->f_0)->f_24)(GT_LOAD_P(GenObj_rest37_004659fc_ptr3, frame.f_80));
            }
            if (state7 == 0xffffffff)
            {
              GT_STORE_P(frame.f_80 , 0);
              state4 = 0xffffffff;
            }
            else
            {
              state4 = state7;
            }
          }
          else
          {
            state4 = state7;
          }
        }
        if (state5 == 0xffffffff)
        {
          if (state4 == 0xffffffff)
            goto label_14;
        }
        else
          if (state4 != 0xffffffff)
        {
          label_14:
          word = 1;

          goto label_15;
        }
        handle = R8U_P(-1);
        if ((entry5 != 0) && ((handle = R8U_P((s32) ((s8) state6)), state6 == 0xffffffff)))
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
          {
            state6 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_004659fc_3, entry5->f_8)));
          }
          else
          {
            state6 = GT_LOAD_FN(GenVfn_004659fc_1, GT_LOAD_P(GenVt_004659fc_ptr5, entry5->f_0)->f_24)(entry5);
          }
          handle = R8U_P((s32) ((s8) state6));
          if (state6 == 0xffffffff)
          {
            entry5 = 0;
            handle = R8U_P(-1);
          }
        }
        if (((u8) entry4->f_10) == '\0')
        {
          state2 = (s32) entry4->f_24;
          goto label_13;
        }
        label_12:
        if (R8U_A(handle) != entry4->f_25)
          goto label_16;

        if (frame.f_6c == 0)
        {
          word = 0;
          *GT_LOAD_P(u32, frame.f_54) = (*GT_LOAD_P(u32, frame.f_54)) | 4;
          goto label_15;
        }
        state5 = (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_8c)) + (-0xc))))) + 1;
        handle3 = R8U_P((u8) frame.f_6c);
        if (((*((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_8c)) + (-8))))) < state5) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_8c)) + (-4)))))))
        {
          gen_callee_46638c_00471840(&frame.f_8c, state5);
          handle = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_8c)) + (-0xc)))));
        }
        else
        {
          handle = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_8c)) + (-0xc)))));
        }
        frame.f_6c = 0;
        GT_LOAD_P(u8, frame.f_8c)[R8U_A(handle)] = (u8) R8U_A(handle3);
        *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_8c)) + (-4)))) = 0;
        *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_8c)) + (-0xc)))) = state5;
        GT_LOAD_P(u8, frame.f_8c)[(s32) state5] = frame.f_48;
      }
      while (1);
    }

    word = 0;
    goto label_15;
  }
  frame.f_6c = 0;
  frame.f_70 = 0;
  frame.f_78 = 0;
  label_15:
  if ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_8c)) + (-0xc))))) == 0)
  {
    state7 = *GT_LOAD_P(u32, frame.f_54);
    label_17:
    state8 = state7 | 4;

    if ((((state7 & 4) == 0) && ((state8 = state7 | 4, frame.f_70 == 0))) && ((frame.f_6c != 0) || ((frame.f_68 != 0) || ((state8 = state7 | 4, (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_8c)) + (-0xc))))) != 0)))))
    {
      state7 = frame.f_78;
      if (frame.f_64 != 0)
      {
        state7 = -frame.f_78;
      }
      *GT_LOAD_P(u32, frame.f_50) = state7;
      goto label_18;
    }
  }
  else
  {
    state7 = (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_8c)) + (-0xc))))) + 1;
    handle3 = R8U_P((u8) frame.f_6c);
    if (((*((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_8c)) + (-8))))) < state7) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_8c)) + (-4)))))))
    {
      gen_callee_46638c_00471840(&frame.f_8c, state7);
    }
    GT_LOAD_P(u8, frame.f_8c)[R8U_A(*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_8c)) + (-0xc)))))] = (u8) R8U_A(handle3);
    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_8c)) + (-4)))) = 0;
    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_8c)) + (-0xc)))) = state7;
    GT_LOAD_P(u8, frame.f_8c)[(s32) state7] = gen_u8_004d7e28;
    handle = gen_callee_6abe7f_0035c568(GT_LOAD_P(s8, entry4->f_8), entry4->f_c, &frame.f_8c);
    if (handle != 0)
    {
      state7 = *GT_LOAD_P(u32, frame.f_54);
      goto label_17;
    }
    state8 = *GT_LOAD_P(u32, frame.f_54);
    *GT_LOAD_P(u32, frame.f_54) = state8 | 4;
    state8 = state8 | 4;
  }

  *GT_LOAD_P(u32, frame.f_54) = state8;
  label_18:
  if (word)
  {
    *GT_LOAD_P(u32, frame.f_54) = (*GT_LOAD_P(u32, frame.f_54)) | 2;
  }

  entry = (GenObj_rest37_004659fc_ptr2 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_8c)) + (-0xc)));
  GT_STORE_P(frame.f_88 , entry5);
  frame.f_84 = state6;
  if ((R8U_A(entry) != R8U_A(gen_arru32_00573498)) && ((handle = gen_callee_4bdea5_fix123e82_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_8c)) + (-4)), 0xffffffff), R8U_A(handle) < 1)))
  {
    gen_callee_7dd099_00470884(entry, frame.f_90);
  }
  return (((u64) frame.f_84) << 32) | ((u32) R8U_A(GT_LOAD_P(GenObj_rest37_004659fc_ptr5, frame.f_88)));
  label_11:
  state3 = ((u8) entry4->f_10);

  word = 0;
  goto label_7;
  label_16:
  state2 = (s32) entry4->f_24;

  goto label_13;
}
