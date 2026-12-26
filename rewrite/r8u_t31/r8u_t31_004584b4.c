/* GT PSP EBOOT 0x004584b4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_004584b4(u32 value, GenObj_t31_arg1_997664 *object2, GenObj_t31_arg2_67acc5 *object3, s32 *object4, u32 *object5, s32 value6, s32 value7, u32 *object8)
{
  GenFrame_004584b4 frame;
  void *handle;
  void *handle2;
  u32 state;
  void *handle3;
  GenObj_t31_004584b4_ptr *entry;
  u32 *handle4;
  u32 state2;
  GenObj_t31_004584b4_ptr3 *entry2;
  u32 *entry3;
  s32 *handle5;
  GenObj_t31_004584b4_ptr6 *entry4;
  u32 offset;
  s32 offset2;
  u32 offset3;
  u32 state3;
  u32 state4;
  GenObj_t31_004584b4_ptr7 *entry5;
  (void) value;
  entry2 = GT_LOAD_P(GenObj_t31_004584b4_ptr3, object2->f_0);
  entry4 = GT_LOAD_P(GenObj_t31_004584b4_ptr6, object3->f_0);
  state3 = object2->f_4;
  state4 = object3->f_4;
  GT_STORE_P(frame.f_5c , object4);
  GT_STORE_P(frame.f_58 , object5);
  GT_STORE_P(frame.f_54 , object8);
  GT_STORE_P(frame.f_60 , (u32 *) gen_callee_00360c80(value7 + 0x6c));
  handle3 = R8U_P(((u8 *) __builtin_alloca(((value6 * 4) + 0x1eU) & 0xfffffff0) - (u8 *) frame.f_80));
  GT_STORE_P(frame.f_50 , (s32 *) R8U_P(R8U_P(R8U_A((void *) handle3) + ((s32) R8U_A(frame.f_80)))));
  frame.f_48 = 0;
  frame.f_44 = 0;
  offset = 0xffffffff;
  entry5 = 0;
  handle5 = (s32 *) R8U_P(R8U_P(R8U_A((void *) handle3) + ((s32) R8U_A(frame.f_80))));
  if (entry2 != 0)
  {
    offset = state3;
    entry5 = (void *) entry2;
    handle5 = (s32 *) R8U_P(R8U_P(R8U_A((void *) handle3) + ((s32) R8U_A(frame.f_80))));
    if (state3 == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
      {
        offset = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry2->f_8)->f_0;
        GT_STORE_P(frame.f_50 , (s32 *) R8U_P(R8U_P(R8U_A((void *) handle3) + ((s32) R8U_A(frame.f_80)))));
      }
      else
      {
        offset = GT_LOAD_FN(GenVfn_004584b4_2, GT_LOAD_P(GenVt_004584b4_ptr3, entry2->f_0)->f_24)(entry2);
      }
      state3 = offset;
      handle5 = (void *) GT_LOAD_P(s32, frame.f_50);
      if (offset == 0xffffffff)
      {
        state3 = 0xffffffff;
        entry5 = 0;
      }
    }
  }
  GT_STORE_P(frame.f_50 , (s32 *) handle5);
  GT_STORE_P(frame.f_68 , 0);
  offset3 = 0xffffffff;
  handle5 = GT_LOAD_P(void, frame.f_68);
  if (entry4 != 0)
  {
    offset3 = state4;
    handle5 = (void *) entry4;
    if (state4 == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
      {
        state4 = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry4->f_8)->f_0;
      }
      else
      {
        state4 = GT_LOAD_FN(GenVfn_004584b4_2, GT_LOAD_P(GenVt_004584b4_ptr6, entry4->f_0)->f_24)(entry4);
      }
      GT_STORE_P(frame.f_68 , 0);
      offset3 = state4;
      if (state4 == 0xffffffff)
      {
        offset3 = 0xffffffff;
        handle5 = GT_LOAD_P(void, frame.f_68);
      }
    }
  }
  GT_STORE_P(frame.f_68 , handle5);
  if (offset == 0xffffffff)
  {
    if (offset3 != 0xffffffff)
      goto label_1;
  }
  else
    if (offset3 == 0xffffffff)
  {
    label_1:
    handle3 = R8U_P(-1);

    if ((entry5 != 0) && ((handle3 = R8U_P((s32) ((s8) state3)), state3 == 0xffffffff)))
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
      {
        state3 = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8)->f_0;
      }
      else
      {
        state3 = GT_LOAD_FN(GenVfn_004584b4_2, GT_LOAD_P(GenVt_004584b4_ptr7, entry5->f_0)->f_24)(entry5);
      }
      handle3 = R8U_P((s32) ((s8) state3));
      if (state3 == 0xffffffff)
      {
        entry5 = 0;
        handle3 = R8U_P(-1);
      }
    }
    if (value6 == 0)
    {
      frame.f_64 = 0;
      label_2:
      frame.f_70 = 0;

    }
    else
    {
      offset2 = 0;
      frame.f_64 = 0;
      entry3 = GT_LOAD_P(u32, frame.f_58);
      handle5 = (void *) GT_LOAD_P(s32, frame.f_50);
      do
      {
        while (1)
        {
          entry = R8U_P(*entry3);
          entry3 = R8U_P(R8U_A((void *) entry3) + 4);
          if (R8U_A(handle3) != R8U_A(GT_LOAD_P(void, entry->f_0)))
            break;
          label_3:
          *handle5 = offset2;

          offset2 = offset2 + 1;
          frame.f_64 = frame.f_64 + 1;
          handle5 = R8U_P(R8U_A((void *) handle5) + 4);
          if (value6 == offset2)
            goto label_4;
        }

        handle = R8U_P(GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*GT_LOAD_P(u32, frame.f_60)))->f_8)(GT_LOAD_P(u32, frame.f_60), (s32) R8U_A(GT_LOAD_P(void, entry->f_0))));
        if (R8U_A(handle3) == R8U_A(handle))
          goto label_3;
        offset2 = offset2 + 1;
      }
      while (value6 != offset2);
      label_4:
      if (frame.f_64 < 2)
        goto label_2;

      frame.f_70 = 0;
      do
      {
        handle5 = (void *) GT_LOAD_P(s32, frame.f_50);
        offset = 1;
        frame.f_80[1] = gen_callee_00331f60(GT_LOAD_P(u32, frame.f_58)[*GT_LOAD_P(s32, frame.f_50)]);
        do
        {
          entry2 = R8U_P(R8U_A((void *) handle5) + 4);
          offset = offset + 1;
          handle5 = R8U_P(R8U_A((void *) handle5) + 4);
          frame.f_80[0] = gen_callee_00331f60(GT_LOAD_P(u32, frame.f_58)[*((u32 *) R8U_P(entry2))]);
          handle4 = R8U_P(R8U_A((void *) frame.f_80) + 1);
          if (frame.f_80[0] < frame.f_80[1])
          {
            handle4 = frame.f_80;
          }
          frame.f_80[1] = *handle4;
        }
        while (offset < frame.f_64);
        if (entry5 != 0)
        {
          if (((u32) R8U_A(GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8))) < ((u32) entry5->f_c))
          {
            GT_STORE_P(entry5->f_8 , R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8)) + 1));
            state3 = 0xffffffff;
          }
          else
          {
            GT_LOAD_FN(GenVfn_004584b4_3, GT_LOAD_P(GenVt_004584b4_ptr7, entry5->f_0)->f_28)(entry5);
            state3 = 0xffffffff;
          }
        }
        frame.f_70 = frame.f_70 + 1;
        if (frame.f_80[1] <= frame.f_70)
          goto label_5;
        offset = 0xffffffff;
        if (entry5 != 0)
        {
          if (state3 == 0xffffffff)
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
            {
              state3 = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8)->f_0;
            }
            else
            {
              state3 = GT_LOAD_FN(GenVfn_004584b4_2, GT_LOAD_P(GenVt_004584b4_ptr7, entry5->f_0)->f_24)(entry5);
            }
            if (state3 == 0xffffffff)
            {
              entry5 = 0;
              offset = 0xffffffff;
            }
            else
            {
              offset = state3;
            }
          }
          else
          {
            offset = state3;
          }
        }
        offset3 = 0xffffffff;
        if (GT_LOAD_P(void, frame.f_68) != 0)
        {
          offset3 = state4;
          if (state4 == 0xffffffff)
          {
            if (R8U_A(((u32 *) GT_LOAD_P(void, frame.f_68))[2]) < R8U_A(((u32 *) GT_LOAD_P(void, frame.f_68))[3]))
            {
              offset3 = (u32) *((u8 *) R8U_P(((u32 *) GT_LOAD_P(void, frame.f_68))[2]));
            }
            else
            {
              offset3 = GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*((u32 *) GT_LOAD_P(void, frame.f_68))))->f_24)(GT_LOAD_P(void, frame.f_68));
            }
            state4 = offset3;
            if (offset3 == 0xffffffff)
            {
              state4 = 0xffffffff;
              GT_STORE_P(frame.f_68 , 0);
            }
          }
        }
        if (offset == 0xffffffff)
        {
          if (offset3 == 0xffffffff)
            goto label_5;
        }
        else
          if (offset3 != 0xffffffff)
          goto label_5;
        offset = 0;
        entry2 = R8U_P(R8U_A((void *) GT_LOAD_P(s32, frame.f_50)) + frame.f_64);
        handle5 = (void *) GT_LOAD_P(s32, frame.f_50);
        do
        {
          while (1)
          {
            handle2 = R8U_P(-1);
            handle = R8U_P(*((s8 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u32, frame.f_58)[*((s32 *) handle5)]) + frame.f_70))));
            if ((entry5 != 0) && ((handle2 = R8U_P((s8) state3), state3 == 0xffffffff)))
            {
              if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
              {
                state3 = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8)->f_0;
              }
              else
              {
                state3 = GT_LOAD_FN(GenVfn_004584b4_2, GT_LOAD_P(GenVt_004584b4_ptr7, entry5->f_0)->f_24)(entry5);
              }
              if (state3 == 0xffffffff)
              {
                state3 = 0xffffffff;
                entry5 = 0;
                handle2 = R8U_P(-1);
              }
              else
              {
                handle2 = R8U_P((s8) state3);
              }
            }
            if (R8U_A(handle) != R8U_A(handle2))
              break;
            offset = offset + 1;
            handle5 = R8U_P(R8U_A((void *) handle5) + 4);
            if (frame.f_64 <= offset)
              goto label_6;
          }

          entry2 = R8U_P(R8U_A((void *) entry2) + (-4));
          offset3 = frame.f_64 - 1;
          *handle5 = R8U_A(GT_LOAD_P(GenVt_004584b4_ptr3, entry2->f_0));
          frame.f_64 = offset3;
        }
        while (offset < offset3);
        label_6:
        ;

      }
      while (1 < frame.f_64);
    }
    if (frame.f_64 == 1)
    {
      if (entry5 != 0)
      {
        if (((u32) R8U_A(GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8))) < ((u32) entry5->f_c))
        {
          GT_STORE_P(entry5->f_8 , R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8)) + 1));
        }
        else
        {
          GT_LOAD_FN(GenVfn_004584b4_3, GT_LOAD_P(GenVt_004584b4_ptr7, entry5->f_0)->f_28)(entry5);
        }
        state3 = 0xffffffff;
      }
      offset3 = frame.f_70 + 1;
      handle3 = R8U_P(GT_LOAD_P(u32, frame.f_58)[*GT_LOAD_P(s32, frame.f_50)]);
      offset = gen_callee2_00331f60(handle3);
      GT_STORE_P(frame.f_6c , (s8 *) R8U_P(R8U_P(R8U_A(handle3) + offset3)));
      if (offset3 < offset)
      {
        do
        {
          if (entry5 == 0)
          {
            state = 0xffffffff;
          }
          else
            if (state3 == 0xffffffff)
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
            {
              state = (u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8));
            }
            else
            {
              state = GT_LOAD_FN(GenVfn_004584b4_2, GT_LOAD_P(GenVt_004584b4_ptr7, entry5->f_0)->f_24)(entry5);
            }
            if (state == 0xffffffff)
            {
              state3 = 0xffffffff;
              entry5 = 0;
            }
            else
            {
              state3 = state;
            }
          }
          else
          {
            state = state3;
          }
          state2 = 0xffffffff;
          if (GT_LOAD_P(void, frame.f_68) != 0)
          {
            state2 = state4;
            if (state4 == 0xffffffff)
            {
              if (R8U_A(((u32 *) GT_LOAD_P(void, frame.f_68))[2]) < R8U_A(((u32 *) GT_LOAD_P(void, frame.f_68))[3]))
              {
                state2 = (u32) *((u8 *) R8U_P(((u32 *) GT_LOAD_P(void, frame.f_68))[2]));
              }
              else
              {
                state2 = GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*((u32 *) GT_LOAD_P(void, frame.f_68))))->f_24)(GT_LOAD_P(void, frame.f_68));
              }
              state4 = state2;
              if (state2 == 0xffffffff)
              {
                state4 = 0xffffffff;
                GT_STORE_P(frame.f_68 , 0);
              }
            }
          }
          if (state == 0xffffffff)
          {
            if (state2 == 0xffffffff)
              break;
          }
          else
            if (state2 != 0xffffffff)
            break;
          handle2 = R8U_P(-1);
          handle = R8U_P(*GT_LOAD_P(s8, frame.f_6c));
          if ((entry5 != 0) && ((handle2 = R8U_P((s8) state3), state3 == 0xffffffff)))
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
            {
              state3 = (u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8));
            }
            else
            {
              state3 = GT_LOAD_FN(GenVfn_004584b4_2, GT_LOAD_P(GenVt_004584b4_ptr7, entry5->f_0)->f_24)(entry5);
            }
            handle2 = R8U_P(-1);
            if (state3 == 0xffffffff)
            {
              state3 = 0xffffffff;
              entry5 = 0;
            }
            else
            {
              handle2 = R8U_P((s8) state3);
            }
          }
          if (R8U_A(handle) != R8U_A(handle2))
            break;
          if (entry5 != 0)
          {
            if (((u32) R8U_A(GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8))) < ((u32) entry5->f_c))
            {
              GT_STORE_P(entry5->f_8 , R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_GenObjNest_004584b4_1, entry5->f_8)) + 1));
            }
            else
            {
              GT_LOAD_FN(GenVfn_004584b4_3, GT_LOAD_P(GenVt_004584b4_ptr7, entry5->f_0)->f_28)(entry5);
            }
            state3 = 0xffffffff;
          }
          offset3 = offset3 + 1;
          GT_STORE_P(frame.f_6c , R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_6c)) + 1));
        }
        while (offset3 != offset);
      }
      if (offset3 == offset)
      {
        *GT_LOAD_P(s32, frame.f_5c) = *GT_LOAD_P(s32, frame.f_50);
        goto label_7;
      }
    }
  }
  label_5:
  *GT_LOAD_P(u32, frame.f_54) = (*GT_LOAD_P(u32, frame.f_54)) | 4;

  label_7:
  return (((u64) state3) << 32) | ((u32) R8U_A(entry5));

}
