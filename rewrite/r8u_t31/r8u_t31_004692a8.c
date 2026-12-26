/* GT PSP EBOOT 0x004692a8 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_004692a8(u32 value, GenObj_t31_arg1_05241b *object2, GenObj_t31_arg2_1f09df *object3, GenObj_t31_arg3_866d21 *value4, u32 *object5, u32 *object6)
{
  GenFrame_004692a8 frame;
  s8 state;
  void *handle;
  s32 state2;
  s8 state3;
  void *handle2;
  u8 *handle3;
  void *handle4;
  u32 word;
  GenObj_t31_004692a8_ptr2 *entry;
  void *handle5;
  GenObj_t31_004692a8_ptr3 *entry2;
  GenObj_t31_004692a8_ptr4 *entry3;
  void *handle6;
  GenObj_t31_004692a8_tmp7 *entry4;
  GenObj_t31_004692a8_ptr5 *entry5;
  u32 state4;
  void *handle7;
  u64 state5;
  (void) value;
  entry3 = GT_LOAD_P(GenObj_t31_004692a8_ptr4, object3->f_0);
  handle7 = R8U_P(object3->f_4);
  entry2 = GT_LOAD_P(GenObj_t31_004692a8_ptr3, object2->f_0);
  handle6 = R8U_P(object2->f_4);
  GT_STORE_P(frame.f_48 , object5);
  GT_STORE_P(frame.f_44 , object6);
  handle = gen_callee2_003582b0(gen_arrs32_00573484);
  entry5 = (GenObj_t31_004692a8_ptr5 *) R8U_P(R8U_P(gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, GT_LOAD_P(GenObj_t31_004692a8_ptr5, value4->f_6c)->f_c)) + (R8U_A(handle) * 4))));
  entry4 = GT_LOAD_P(GenVt_004692a8_ptr5, entry5->f_0);
  frame.f_34 = 0;
  GT_STORE_P(frame.f_4c , (void *) (&value4->f_6c));
  frame.f_38 = 0;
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
    gen_callee_004621c4(entry, GT_LOAD_P(GenObj_t31_004692a8_ptr5, frame.f_4c));
    gen_callee3_003582f8(GT_LOAD_P(GenVt_004692a8_ptr5, GT_LOAD_P(GenObj_t31_004692a8_ptr5, frame.f_4c)->f_0), entry, handle);
    entry4 = GT_LOAD_P(GenVt_004692a8_ptr5, entry5->f_0);
  }
  GT_STORE_P(frame.f_50 , (s8 *) R8U_P(R8U_P(R8U_A((void *) entry4) + 0x4a)));
  frame.f_7c = value4->f_c & 0x4a;
  state4 = 8;
  if ((frame.f_7c != 0x40) && ((state4 = 0x10, frame.f_7c != 8)))
  {
    state4 = 10;
  }
  handle5 = R8U_P(0xffffffff);
  entry5 = 0;
  if (entry2 != 0)
  {
    handle5 = handle6;
    entry5 = (void *) entry2;
    if (R8U_A(handle6) == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
      {
        handle5 = R8U_P((u32) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry2->f_8)->f_0);
      }
      else
      {
        handle5 = R8U_P(GT_LOAD_FN(GenVfn_004692a8_1, GT_LOAD_P(GenVt_004692a8_ptr3, entry2->f_0)->f_24)(entry2));
      }
      handle6 = handle5;
      if (R8U_A(handle5) == 0xffffffff)
      {
        handle6 = R8U_P(0xffffffff);
        entry5 = 0;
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
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry3->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry3->f_c)))
      {
        handle2 = R8U_P((u32) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry3->f_8)->f_0);
      }
      else
      {
        handle2 = R8U_P(GT_LOAD_FN(GenVfn_004692a8_1, GT_LOAD_P(GenVt_004692a8_ptr4, entry3->f_0)->f_24)(entry3));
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
  if (R8U_A(handle5) == 0xffffffff)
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
      handle = R8U_P(-1);

      if ((entry5 != 0) && ((handle = R8U_P((s32) ((s8) R8U_A(handle6))), R8U_A(handle6) == 0xffffffff)))
      {
        if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
        {
          handle6 = R8U_P((u32) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)->f_0);
        }
        else
        {
          handle6 = R8U_P(GT_LOAD_FN(GenVfn_004692a8_1, GT_LOAD_P(GenVt_004692a8_ptr5, entry5->f_0)->f_24)(entry5));
        }
        handle = R8U_P((s32) ((s8) R8U_A(handle6)));
        if (R8U_A(handle6) == 0xffffffff)
        {
          entry5 = 0;
          handle = R8U_P(-1);
        }
      }
      frame.f_58 = (u32) (*GT_LOAD_P(s8, frame.f_50) == R8U_A(handle));
      if (frame.f_58 == 0)
      {
        state3 = ((u8) entry4->f_10);
        if (R8U_A(handle) == R8U_A(GT_LOAD_P(s8, frame.f_50)[1]))
          goto label_2;
        frame.f_58 = 0;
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
            frame.f_5c = 0;
            goto label_4;
          }
          label_3:
          handle5 = R8U_P(0xffffffff);

          if (entry5 != 0)
          {
            handle3 = GT_LOAD_P(void, entry5->f_c);
            if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)) < R8U_A(handle3))
            {
              GT_STORE_P(entry5->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)) + 1)));
            }
            else
            {
              GT_LOAD_FN(GenVfn_004692a8_2, GT_LOAD_P(GenVt_004692a8_ptr5, entry5->f_0)->f_28)(entry5);
              handle3 = GT_LOAD_P(void, entry5->f_c);
            }
            if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)) < R8U_A(handle3))
            {
              handle5 = R8U_P((u32) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)->f_0);
            }
            else
            {
              handle5 = R8U_P(GT_LOAD_FN(GenVfn_004692a8_1, GT_LOAD_P(GenVt_004692a8_ptr5, entry5->f_0)->f_24)(entry5));
            }
            handle6 = handle5;
            if (R8U_A(handle5) == 0xffffffff)
            {
              handle6 = R8U_P(0xffffffff);
              entry5 = 0;
            }
          }
          handle2 = R8U_P(0xffffffff);
          if (GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80) != 0)
          {
            handle2 = handle7;
            if (R8U_A(handle7) == 0xffffffff)
            {
              if (R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80))[2]) < R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80))[3]))
              {
                handle2 = R8U_P((u32) *((u8 *) R8U_P(((u32 *) GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80))[2])));
              }
              else
              {
                handle2 = R8U_P(GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*((u32 *) GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80))))->f_24)(GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80)));
              }
              handle7 = handle2;
              if (R8U_A(handle2) == 0xffffffff)
              {
                handle7 = R8U_P(0xffffffff);
                GT_STORE_P(frame.f_80 , 0);
              }
            }
          }
          if (R8U_A(handle5) == 0xffffffff)
          {
            if (R8U_A(handle2) != 0xffffffff)
              goto label_5;
            state3 = ((u8) entry4->f_10);
          }
          else
          {
            if (R8U_A(handle2) == 0xffffffff)
            {
              label_5:
              handle = R8U_P(-1);

              if ((entry5 != 0) && ((handle = R8U_P((s32) ((s8) R8U_A(handle6))), R8U_A(handle6) == 0xffffffff)))
              {
                if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
                {
                  handle6 = R8U_P((u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)));
                }
                else
                {
                  handle6 = R8U_P(GT_LOAD_FN(GenVfn_004692a8_1, GT_LOAD_P(GenVt_004692a8_ptr5, entry5->f_0)->f_24)(entry5));
                }
                handle = R8U_P((s32) ((s8) R8U_A(handle6)));
                if (R8U_A(handle6) == 0xffffffff)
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
          frame.f_5c = 0;
          frame.f_54 = 1;
          goto label_7;
        }

      }
      label_6:
      frame.f_5c = 0;

      label_4:
      do
      {
        if (state3 == '\0')
        {
          state = entry4->f_24;
        }
        else
        {
          if (R8U_A(handle) == entry4->f_25)
          {
            frame.f_54 = 0;
            goto label_7;
          }
          state = entry4->f_24;
        }
        if (R8U_A(handle) == state)
        {
          frame.f_54 = 0;
          goto label_7;
        }
        if (R8U_A(handle) == R8U_A(GT_LOAD_P(s8, frame.f_50)[4]))
        {
          if ((frame.f_5c != 0) && (state4 != 10))
            goto label_8;
          frame.f_5c = 1;
        }
        else
        {
          if (frame.f_5c == 0)
          {
            frame.f_54 = 0;
            goto label_7;
          }
          label_8:
          if ((R8U_A(handle) != R8U_A(GT_LOAD_P(s8, frame.f_50)[2])) && (R8U_A(handle) != R8U_A(GT_LOAD_P(s8, frame.f_50)[3])))
          {
            frame.f_5c = 1;
            frame.f_54 = 0;
            if (frame.f_7c != 0)
              goto label_7;
            state4 = 8;
            frame.f_5c = 1;
            frame.f_54 = 0;
            frame.f_60 = 8;
            goto label_9;
          }

          if ((frame.f_7c != 0) && (state4 != 0x10))
          {
            frame.f_5c = 1;
            frame.f_54 = 0;
            frame.f_60 = state4;
            goto label_9;
          }
          state4 = 0x10;
          frame.f_5c = 0;
        }
        handle5 = R8U_P(0xffffffff);
        if (entry5 != 0)
        {
          handle3 = GT_LOAD_P(void, entry5->f_c);
          if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)) < R8U_A(handle3))
          {
            GT_STORE_P(entry5->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)) + 1)));
          }
          else
          {
            GT_LOAD_FN(GenVfn_004692a8_2, GT_LOAD_P(GenVt_004692a8_ptr5, entry5->f_0)->f_28)(entry5);
            handle3 = GT_LOAD_P(void, entry5->f_c);
          }
          if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)) < R8U_A(handle3))
          {
            handle5 = R8U_P((u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)));
          }
          else
          {
            handle5 = R8U_P(GT_LOAD_FN(GenVfn_004692a8_1, GT_LOAD_P(GenVt_004692a8_ptr5, entry5->f_0)->f_24)(entry5));
          }
          handle6 = handle5;
          if (R8U_A(handle5) == 0xffffffff)
          {
            handle6 = R8U_P(0xffffffff);
            entry5 = 0;
          }
        }
        handle2 = R8U_P(0xffffffff);
        if (GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80) != 0)
        {
          handle2 = handle7;
          if (R8U_A(handle7) == 0xffffffff)
          {
            if (R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80))[2]) < R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80))[3]))
            {
              handle2 = R8U_P((u32) *((u8 *) R8U_P(((u32 *) GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80))[2])));
            }
            else
            {
              handle2 = R8U_P(GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*((u32 *) GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80))))->f_24)(GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80)));
            }
            handle7 = handle2;
            if (R8U_A(handle2) == 0xffffffff)
            {
              handle7 = R8U_P(0xffffffff);
              GT_STORE_P(frame.f_80 , 0);
            }
          }
        }
        if (R8U_A(handle5) == 0xffffffff)
        {
          if (R8U_A(handle2) == 0xffffffff)
          {
            state3 = ((u8) entry4->f_10);
            goto label_10;
          }
        }
        else
          if (R8U_A(handle2) != 0xffffffff)
        {
          state3 = ((u8) entry4->f_10);
          label_10:
          frame.f_54 = 1;

          goto label_7;
        }
        handle = R8U_P(-1);
        if ((entry5 != 0) && ((handle = R8U_P((s32) ((s8) R8U_A(handle6))), R8U_A(handle6) == 0xffffffff)))
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
          {
            handle6 = R8U_P((u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)));
          }
          else
          {
            handle6 = R8U_P(GT_LOAD_FN(GenVfn_004692a8_1, GT_LOAD_P(GenVt_004692a8_ptr5, entry5->f_0)->f_24)(entry5));
          }
          handle = R8U_P((s32) ((s8) R8U_A(handle6)));
          if (R8U_A(handle6) == 0xffffffff)
          {
            entry5 = 0;
            handle = R8U_P(-1);
          }
        }
        if (frame.f_5c == 0)
          goto label_11;
        state3 = ((u8) entry4->f_10);
        frame.f_5c = 1;
      }
      while (1);

    }
    state3 = ((u8) entry4->f_10);
  }
  frame.f_5c = 0;
  handle = 0;
  frame.f_54 = 1;
  frame.f_58 = 0;
  label_7:
  frame.f_60 = 0x16;

  if (state4 != 0x10)
  {
    frame.f_60 = state4;
  }
  label_9:
  GT_STORE_P(frame.f_9c , (void *) gen_arru8_005734a4);

  if (state3 != '\0')
  {
    gen_callee2_00471840(&frame.f_9c, 0x20);
  }
  frame.f_84 = -0x80000000;
  frame.f_88 = 0;
  if (frame.f_58 == 0)
  {
    frame.f_88 = 0xffffffff;
    frame.f_84 = 0x7fffffff;
  }
  state5 = gen_callee_0036c2b4(frame.f_88, frame.f_84, state4, 0);
  GT_STORE_P(frame.f_78 , R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_50)) + 4));
  if (frame.f_54 == 0)
  {
    frame.f_40 = R8U_A(gen_u8_004d7e28);
    frame.f_68 = 0;
    frame.f_70 = 0;
    frame.f_6c = 0;
    frame.f_64 = 0;
    frame.f_90 = R8U_A(handle7);
    if (((u8) entry4->f_10) != '\0')
      goto label_12;
    state2 = (s32) entry4->f_24;
    label_13:
    if (R8U_A(handle) != state2)
    {
      handle = gen_callee2_00375998(GT_LOAD_P(void, frame.f_78), handle, frame.f_60);
      if (handle != 0)
      {
        handle = R8U_P(R8U_A(handle) - ((s32) R8U_A(GT_LOAD_P(void, frame.f_78))));
        if (0xf < R8U_A(handle))
        {
          handle = R8U_P(R8U_A(handle) + (-6));
        }
        if (state5 < ((((u64) frame.f_6c) << 32) | ((u32) frame.f_70)))
        {
          frame.f_68 = 1;
        }
        else
        {
          handle7 = R8U_P((u32) (((u64) state4) * ((u64) frame.f_70)));
          handle5 = R8U_P(((s32) ((((u64) state4) * ((u64) frame.f_70)) >> 0x20)) + (state4 * frame.f_6c));
          handle2 = R8U_P((frame.f_84 - (R8U_A(handle) >> 0x1f)) - ((u32) (frame.f_88 < (frame.f_88 - R8U_A(handle)))));
          word = 0;
          if ((R8U_A(handle2) < R8U_A(handle5)) || ((R8U_A(handle2) == R8U_A(handle5)) && ((frame.f_88 - R8U_A(handle)) < R8U_A(handle7))))
          {
            word = 1;
          }
          frame.f_70 = R8U_A(handle7) + R8U_A(handle);
          frame.f_6c = (((u32) (frame.f_70 < R8U_A(handle7))) + R8U_A(handle5)) + (R8U_A(handle) >> 0x1f);
          frame.f_64 = frame.f_64 + 1;
          frame.f_68 = frame.f_68 | word;
        }
        do
        {
          handle7 = R8U_P(0xffffffff);
          if (entry5 != 0)
          {
            handle3 = GT_LOAD_P(void, entry5->f_c);
            if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)) < R8U_A(handle3))
            {
              GT_STORE_P(entry5->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)) + 1)));
            }
            else
            {
              GT_LOAD_FN(GenVfn_004692a8_2, GT_LOAD_P(GenVt_004692a8_ptr5, entry5->f_0)->f_28)(entry5);
              handle3 = GT_LOAD_P(void, entry5->f_c);
            }
            if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)) < R8U_A(handle3))
            {
              handle7 = R8U_P((u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)));
            }
            else
            {
              handle7 = R8U_P(GT_LOAD_FN(GenVfn_004692a8_1, GT_LOAD_P(GenVt_004692a8_ptr5, entry5->f_0)->f_24)(entry5));
            }
            handle6 = handle7;
            if (R8U_A(handle7) == 0xffffffff)
            {
              handle6 = R8U_P(0xffffffff);
              entry5 = 0;
            }
          }
          handle5 = R8U_P(0xffffffff);
          if (GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80) != 0)
          {
            if (frame.f_90 == 0xffffffff)
            {
              if (R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80))[2]) < R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80))[3]))
              {
                frame.f_90 = (u32) *((u8 *) R8U_P(((u32 *) GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80))[2]));
              }
              else
              {
                frame.f_90 = GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*((u32 *) GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80))))->f_24)(GT_LOAD_P(GenObj_t31_004692a8_ptr4, frame.f_80));
              }
              if (frame.f_90 == 0xffffffff)
              {
                GT_STORE_P(frame.f_80 , 0);
                handle5 = R8U_P(0xffffffff);
              }
              else
              {
                handle5 = R8U_P(frame.f_90);
              }
            }
            else
            {
              handle5 = R8U_P(frame.f_90);
            }
          }
          if (R8U_A(handle7) == 0xffffffff)
          {
            if (R8U_A(handle5) == 0xffffffff)
              goto label_14;
          }
          else
            if (R8U_A(handle5) != 0xffffffff)
          {
            label_14:
            frame.f_54 = 1;

            goto label_15;
          }
          handle = R8U_P(-1);
          if ((entry5 != 0) && ((handle = R8U_P((s32) ((s8) R8U_A(handle6))), R8U_A(handle6) == 0xffffffff)))
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c)))
            {
              handle6 = R8U_P((u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004692a8_3, entry5->f_8)));
            }
            else
            {
              handle6 = R8U_P(GT_LOAD_FN(GenVfn_004692a8_1, GT_LOAD_P(GenVt_004692a8_ptr5, entry5->f_0)->f_24)(entry5));
            }
            handle = R8U_P((s32) ((s8) R8U_A(handle6)));
            if (R8U_A(handle6) == 0xffffffff)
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

          if (frame.f_64 == 0)
          {
            frame.f_54 = 0;
            *GT_LOAD_P(u32, frame.f_48) = (*GT_LOAD_P(u32, frame.f_48)) | 4;
            goto label_15;
          }
          handle7 = R8U_P((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-0xc))))) + 1);
          handle4 = R8U_P((u8) frame.f_64);
          if (((*((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-8))))) < R8U_A(handle7)) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-4)))))))
          {
            gen_callee3_00471840(&frame.f_9c, handle7);
            handle = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-0xc)))));
          }
          else
          {
            handle = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-0xc)))));
          }
          frame.f_64 = 0;
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c))[R8U_A(handle)], (void *) handle4);
          *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-4)))) = 0;
          *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-0xc)))) = R8U_A(handle7);
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c))[R8U_A(handle7)], R8U_P(frame.f_40));
        }
        while (1);
      }
    }

    frame.f_54 = 0;
    goto label_15;
  }
  frame.f_64 = 0;
  frame.f_68 = 0;
  frame.f_70 = 0;
  frame.f_6c = 0;
  label_15:
  if ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-0xc))))) == 0)
  {
    handle7 = R8U_P(*GT_LOAD_P(u32, frame.f_48));
    label_17:
    if ((((R8U_A(handle7) & 4) == 0) && (frame.f_68 == 0)) && ((frame.f_64 != 0) || ((frame.f_5c != 0) || ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-0xc))))) != 0))))
    {
      if (frame.f_58 == 0)
      {
        *GT_LOAD_P(u32, frame.f_44) = frame.f_70;
        GT_LOAD_P(u32, frame.f_44)[1] = (u32) R8U_A(frame.f_6c);
      }
      else
      {
        frame.f_70 = -frame.f_70;
        frame.f_6c = (-((u32) (frame.f_70 != 0))) - frame.f_6c;
        *GT_LOAD_P(u32, frame.f_44) = frame.f_70;
        GT_LOAD_P(u32, frame.f_44)[1] = (u32) R8U_A(frame.f_6c);
      }
      goto label_18;
    }

  }
  else
  {
    handle7 = R8U_P((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-0xc))))) + 1);
    handle4 = R8U_P((u8) frame.f_64);
    if (((*((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-8))))) < R8U_A(handle7)) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-4)))))))
    {
      gen_callee3_00471840(&frame.f_9c, handle7);
    }
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c))[*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-0xc))))], (void *) handle4);
    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-4)))) = 0;
    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-0xc)))) = R8U_A(handle7);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c))[R8U_A(handle7)], R8U_P(gen_u8_004d7e28));
    handle = gen_callee_0035c568(GT_LOAD_P(s8, entry4->f_8), entry4->f_c, &frame.f_9c);
    if (handle != 0)
    {
      handle7 = R8U_P(*GT_LOAD_P(u32, frame.f_48));
      goto label_17;
    }
    handle7 = R8U_P((*GT_LOAD_P(u32, frame.f_48)) | 4);
    *GT_LOAD_P(u32, frame.f_48) = R8U_A(handle7);
  }

  *GT_LOAD_P(u32, frame.f_48) = R8U_A(handle7) | 4;
  label_18:
  if (frame.f_54 != 0)
  {
    *GT_LOAD_P(u32, frame.f_48) = (*GT_LOAD_P(u32, frame.f_48)) | 2;
  }

  entry = (GenObj_t31_004692a8_ptr2 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-0xc)));
  GT_STORE_P(frame.f_98 , entry5);
  frame.f_94 = R8U_A(handle6);
  if ((R8U_A(entry) != R8U_A(gen_arru32_00573498)) && ((handle = gen_callee2_0035c804(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004692a8_ptr2, frame.f_9c)) + (-4)), 0xffffffff), R8U_A(handle) < 1)))
  {
    gen_callee_00470884(entry);
  }
  return (((u64) frame.f_94) << 32) | ((u32) R8U_A(GT_LOAD_P(GenObj_t31_004692a8_ptr5, frame.f_98)));
  label_11:
  state3 = ((u8) entry4->f_10);

  frame.f_54 = 0;
  goto label_7;
  label_16:
  state2 = (s32) entry4->f_24;

  goto label_13;
}
