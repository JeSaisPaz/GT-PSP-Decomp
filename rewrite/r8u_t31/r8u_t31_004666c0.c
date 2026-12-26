/* GT PSP EBOOT 0x004666c0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_004666c0(u32 value, GenObj_t31_arg1_2df70a *object2, GenObj_t31_arg2_a3a5fa *object3, GenObj_t31_arg3_477e9a *value4, u32 *object5, u8 *object6)
{
  GenFrame_004666c0 frame;
  u8 word;
  u8 word2;
  s32 result;
  u32 state;
  GenObj_t31_004666c0_ptr *entry;
  u32 state2;
  u8 *handle;
  GenObj_t31_004666c0_ptr3 *entry2;
  s8 state3;
  u32 state4;
  GenObj_t31_004666c0_ptr4 *entry3;
  u32 offset;
  GenObj_t31_004666c0_tmp6 *entry4;
  u32 state5;
  GenObj_t31_004666c0_ptr5 *entry5;
  u64 result2;
  entry2 = GT_LOAD_P(GenObj_t31_004666c0_ptr3, object2->f_0);
  entry3 = GT_LOAD_P(GenObj_t31_004666c0_ptr4, object3->f_0);
  frame.f_40 = 0;
  frame.f_3c = 0;
  state4 = object2->f_4;
  state5 = object3->f_4;
  GT_STORE_P(frame.f_48 , object5);
  GT_STORE_P(frame.f_44 , object6);
  if ((value4->f_c & 1) == 0)
  {
    frame.f_80[0] = 0xffffffff;
    GT_STORE_P(frame.f_74 , entry3);
    frame.f_70 = state5;
    GT_STORE_P(frame.f_6c , entry2);
    frame.f_68 = state4;
    result2 = gen_callee_004659fc(value, &frame.f_6c, &frame.f_74, value4, object5, frame.f_80);
    if (frame.f_80[0] < 2)
    {
      *GT_LOAD_P(u8, frame.f_44) = frame.f_80[0] != 0;
      return result2;
    }
    *GT_LOAD_P(u32, frame.f_48) = *GT_LOAD_P(u32, frame.f_48) | 4;
    return result2;
  }
  result = gen_callee_003582b0(gen_arrs32_00573484);
  entry5 = (GenObj_t31_004666c0_ptr5 *) R8U_P(R8U_P(GT_LOAD_P(void, GT_LOAD_P(GenObj_t31_004666c0_ptr5, value4->f_6c)->f_c) + (result * 4)));
  entry4 = GT_LOAD_P(GenVt_004666c0_ptr5, entry5->f_0);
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
    gen_callee_004621c4(entry, &value4->f_6c);
    gen_callee4_003582f8(GT_LOAD_P(GenObj_t31_004666c0_ptr5, value4->f_6c), entry, result);
    entry4 = GT_LOAD_P(GenVt_004666c0_ptr5, entry5->f_0);
  }
  entry5 = 0;
  offset = 0xffffffff;
  if (entry2 != 0)
  {
    entry5 = (void *) entry2;
    offset = state4;
    if (state4 == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004666c0_4, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
      {
        offset = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_004666c0_4, entry2->f_8)->f_0;
      }
      else
      {
        offset = GT_LOAD_FN(GenVfn_004666c0_1, GT_LOAD_P(GenVt_004666c0_ptr3, entry2->f_0)->f_24)(entry2);
      }
      state4 = offset;
      if (offset == 0xffffffff)
      {
        state4 = 0xffffffff;
        entry5 = 0;
      }
    }
  }
  GT_STORE_P(frame.f_50 , 0);
  state2 = 0xffffffff;
  if (entry3 != 0)
  {
    state2 = state5;
    GT_STORE_P(frame.f_50 , entry3);
    if (state5 == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004666c0_4, entry3->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry3->f_c)))
      {
        state2 = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_004666c0_4, entry3->f_8)->f_0;
      }
      else
      {
        state2 = GT_LOAD_FN(GenVfn_004666c0_1, GT_LOAD_P(GenVt_004666c0_ptr4, entry3->f_0)->f_24)(entry3);
      }
      state5 = state2;
      GT_STORE_P(frame.f_50 , entry3);
      if (state2 == 0xffffffff)
      {
        state5 = 0xffffffff;
        GT_STORE_P(frame.f_50 , 0);
      }
    }
  }
  if (offset == 0xffffffff)
  {
    if (state2 == 0xffffffff)
      goto label_1;
    label_2:
    word2 = 0;

    word = 1;
    frame.f_4c = 1;
    offset = 0;
    do
    {
      while (1)
      {
        state3 = -1;
        if ((entry5 != 0) && ((state3 = (s8) state4, state4 == 0xffffffff)))
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004666c0_4, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
          {
            state4 = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_004666c0_4, entry5->f_8)->f_0;
          }
          else
          {
            state4 = GT_LOAD_FN(GenVfn_004666c0_1, GT_LOAD_P(GenVt_004666c0_ptr5, entry5->f_0)->f_24)(entry5);
          }
          state3 = (s8) state4;
          if (state4 == 0xffffffff)
          {
            entry5 = 0;
            state3 = -1;
          }
        }
        if (word)
        {
          state2 = entry4->f_20_u32;
          if (state2 <= offset)
            goto label_3;
          word = (*((s8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, entry4->f_1c)) + offset)))) == state3;
        }
        if (frame.f_4c != 0)
        {
          if (entry4->f_18 <= offset)
          {
            frame.f_4c = 1;
            goto label_4;
          }
          frame.f_4c = (u32) ((*((s8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, entry4->f_14)) + offset)))) == state3);
        }
        if ((!word) && (frame.f_4c == 0))
          goto label_5;
        state2 = 0xffffffff;
        if (entry5 != 0)
        {
          handle = GT_LOAD_P(void, entry5->f_c);
          if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004666c0_4, entry5->f_8)) < R8U_A(handle))
          {
            GT_STORE_P(entry5->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004666c0_4, entry5->f_8)) + 1)));
          }
          else
          {
            GT_LOAD_FN(GenVfn_004666c0_2, GT_LOAD_P(GenVt_004666c0_ptr5, entry5->f_0)->f_28)(entry5);
            handle = GT_LOAD_P(void, entry5->f_c);
          }
          if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004666c0_4, entry5->f_8)) < R8U_A(handle))
          {
            state2 = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_004666c0_4, entry5->f_8)->f_0;
          }
          else
          {
            state2 = GT_LOAD_FN(GenVfn_004666c0_1, GT_LOAD_P(GenVt_004666c0_ptr5, entry5->f_0)->f_24)(entry5);
          }
          state4 = state2;
          if (state2 == 0xffffffff)
          {
            state4 = 0xffffffff;
            entry5 = 0;
          }
        }
        state = 0xffffffff;
        if (GT_LOAD_P(GenObj_t31_004666c0_ptr4, frame.f_50) != 0)
        {
          state = state5;
          if (state5 == 0xffffffff)
          {
            if (R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004666c0_ptr4, frame.f_50))[2]) < R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004666c0_ptr4, frame.f_50))[3]))
            {
              state = (u32) *((u8 *) R8U_P(((u32 *) GT_LOAD_P(GenObj_t31_004666c0_ptr4, frame.f_50))[2]));
            }
            else
            {
              state = GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*((u32 *) GT_LOAD_P(GenObj_t31_004666c0_ptr4, frame.f_50))))->f_24)(GT_LOAD_P(GenObj_t31_004666c0_ptr4, frame.f_50));
            }
            state5 = state;
            if (state == 0xffffffff)
            {
              state5 = 0xffffffff;
              GT_STORE_P(frame.f_50 , 0);
            }
          }
        }
        if (state2 != 0xffffffff)
          break;
        if (state == 0xffffffff)
        {
          word2 = 1;
        }
        label_6:
        offset = offset + 1;

        if (word2)
        {
          word2 = 1;
          goto label_4;
        }
      }

      if (state != 0xffffffff)
      {
        word2 = 1;
        goto label_6;
      }
      offset = offset + 1;
    }
    while (!word2);
    word2 = 1;
    label_4:
    if (word)
    {
      state2 = entry4->f_20_u32;
      label_3:
      if (state2 == offset)
      {
        label_7:
        *GT_LOAD_P(u8, frame.f_44) = 0;

        goto label_8;
      }

    }

  }
  else
  {
    if (state2 == 0xffffffff)
      goto label_2;
    label_1:
    word2 = 1;

    offset = 0;
    frame.f_4c = 1;
    if (entry4->f_20 == 0)
      goto label_7;
  }
  if ((frame.f_4c == 0) || (entry4->f_18 != offset))
  {
    label_5:
    *GT_LOAD_P(u32, frame.f_48) = (*GT_LOAD_P(u32, frame.f_48)) | 4;

  }
  else
  {
    *GT_LOAD_P(u8, frame.f_44) = 1;
  }
  label_8:
  if (!word2)
  {
    return (((u64) state4) << 32) | ((u32) R8U_A(entry5));
  }

  *GT_LOAD_P(u32, frame.f_48) = (*GT_LOAD_P(u32, frame.f_48)) | 2;
  return (((u64) state4) << 32) | ((u32) R8U_A(entry5));
}
