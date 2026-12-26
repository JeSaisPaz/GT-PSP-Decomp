/* GT PSP EBOOT 0x0045b3e4 - leaf helper */
#include "r8u_t35.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *r8u_rest37_0045b3e4(GenObj_rest37_arg0_8c1e43 *value, s8 value2, GenObj_rest37_arg3_30506e *object3, GenObj_rest37_arg3_30506e *object4, s32 value5, s32 value6, s8 value7)
{
  GenFrame_0045b3e4 frame;
  u8 word;
  s8 state;
  s8 state2;
  GenObj_rest37_0045b3e4_ptr *entry;
  u8 *handle;
  u8 *handle2;
  u8 *handle3;
  u8 *handle4;
  u8 *handle5;
  u32 state3;
  s32 offset;
  s8 state4;
  s32 offset2;
  s8 *handle6;
  handle = frame.f_130;
  handle2 = frame.f_130;
  handle3 = frame.f_130;
  handle4 = frame.f_130;
  handle5 = frame.f_130;
  value5 = value5 - value6;
  state3 = value->f_c & 0xb0;
  if (state3 == 0x20)
  {
    gen_callee_50e2f2_00375a88(object3, object4, value6);
    return gen_callee_65709b_fixc878be_00332018(R8U_P(R8U_A((void *) object3) + value6), (s32) value2, value5);
  }
  if ((state3 == 0x10) && (value7 != '\0'))
  {
    entry = gen_callee_5f7f43_fix21f5d0_00360c80(R8U_P(R8U_A((void *) value) + 0x6c));
    state2 = (s8) entry->f_1c;
    if (state2 == '\0')
    {
      offset2 = 0;
      do
      {
        *handle = (s8) offset2;
        offset = offset2 + 1;
        handle = R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) frame.f_130) + offset2))) + 1);
        offset2 = offset;
      }
      while (offset != 0x100);
      GT_LOAD_FN(GenVfn_0045b3e4_1, GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0)->f_1c)(entry, frame.f_130, R8U_A((void *) frame.f_130) + 0x100, ((s32) R8U_A(entry)) + 0x1d);
      entry->f_1c_u8 = 1;
      offset2 = gen_callee_bc2f3f_00332170(frame.f_130, ((s32) R8U_A(entry)) + 0x1d, 0x100);
      if (offset2 == 0)
      {
        offset2 = GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0);
      }
      else
      {
        entry->f_1c_u8 = 2;
        offset2 = GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0);
      }
      state = GT_LOAD_FN(GenVfn_0045b3e4_2, GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0)->f_18)(entry, 0x2d);
      state2 = (s8) entry->f_1c;
    }
    else
    {
      state = entry->f_4a;
    }
    state4 = object4->f_0;
    if (state == state4)
    {
      label_1:
      word = 1;

    }
    else
    {
      if (state2 == '\0')
      {
        offset2 = 0;
        do
        {
          *handle3 = (s8) offset2;
          offset = offset2 + 1;
          handle3 = R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) frame.f_130) + offset2))) + 1);
          offset2 = offset;
        }
        while (offset != 0x100);
        GT_LOAD_FN(GenVfn_0045b3e4_1, GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0)->f_1c)(entry, frame.f_130, R8U_A((void *) frame.f_130) + 0x100, ((s32) R8U_A(entry)) + 0x1d);
        entry->f_1c_u8 = 1;
        offset2 = gen_callee_bc2f3f_00332170(frame.f_130, ((s32) R8U_A(entry)) + 0x1d, 0x100);
        if (offset2 == 0)
        {
          offset2 = GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0);
        }
        else
        {
          entry->f_1c_u8 = 2;
          offset2 = GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0);
        }
        state = GT_LOAD_FN(GenVfn_0045b3e4_2, GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0)->f_18)(entry, 0x2b);
        state2 = (s8) entry->f_1c;
        state4 = object4->f_0;
      }
      else
      {
        state = (s8) entry->f_48;
      }
      word = 0;
      if (state == state4)
        goto label_1;
    }
    if (state2 == '\0')
    {
      offset2 = 0;
      do
      {
        *handle2 = (s8) offset2;
        offset = offset2 + 1;
        handle2 = R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) frame.f_130) + offset2))) + 1);
        offset2 = offset;
      }
      while (offset != 0x100);
      GT_LOAD_FN(GenVfn_0045b3e4_1, GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0)->f_1c)(entry, frame.f_130, R8U_A((void *) frame.f_130) + 0x100, ((s32) R8U_A(entry)) + 0x1d);
      entry->f_1c_u8 = 1;
      offset2 = gen_callee_bc2f3f_00332170(frame.f_130, ((s32) R8U_A(entry)) + 0x1d, 0x100);
      if (offset2 == 0)
      {
        offset2 = GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0);
      }
      else
      {
        entry->f_1c_u8 = 2;
        offset2 = GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0);
      }
      state2 = GT_LOAD_FN(GenVfn_0045b3e4_2, GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0)->f_18)(entry, 0x30);
      state4 = object4->f_0;
    }
    else
    {
      state2 = entry->f_4d;
    }
    if ((state2 == state4) && (1 < value6))
    {
      if (((s8) entry->f_1c) == '\0')
      {
        offset2 = 0;
        do
        {
          *handle4 = (s8) offset2;
          offset = offset2 + 1;
          handle4 = R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) frame.f_130) + offset2))) + 1);
          offset2 = offset;
        }
        while (offset != 0x100);
        GT_LOAD_FN(GenVfn_0045b3e4_1, GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0)->f_1c)(entry, frame.f_130, R8U_A((void *) frame.f_130) + 0x100, ((s32) R8U_A(entry)) + 0x1d);
        entry->f_1c_u8 = 1;
        offset2 = gen_callee_bc2f3f_00332170(frame.f_130, ((s32) R8U_A(entry)) + 0x1d, 0x100);
        if (offset2 == 0)
        {
          offset2 = GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0);
        }
        else
        {
          entry->f_1c_u8 = 2;
          offset2 = GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0);
        }
        state2 = GT_LOAD_FN(GenVfn_0045b3e4_2, GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0)->f_18)(entry, 0x78);
        state = object4->f_1;
      }
      else
      {
        state2 = entry->f_95;
        state = object4->f_1;
      }
      handle6 = &object4->f_1;
      if (state2 != state)
      {
        if (((s8) entry->f_1c) == '\0')
        {
          offset2 = 0;
          do
          {
            *handle5 = (s8) offset2;
            offset = offset2 + 1;
            handle5 = R8U_P((R8U_A(frame.f_130) + offset2) + 1);
            offset2 = offset;
          }
          while (offset != 0x100);
          GT_LOAD_FN(GenVfn_0045b3e4_1, GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0)->f_1c)(entry, frame.f_130, R8U_A(frame.f_130) + 0x100, ((s32) R8U_A(entry)) + 0x1d);
          entry->f_1c_u8 = 1;
          offset2 = gen_callee_bc2f3f_00332170(frame.f_130, ((s32) R8U_A(entry)) + 0x1d, 0x100);
          if (offset2 == 0)
          {
            offset2 = GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0);
          }
          else
          {
            entry->f_1c_u8 = 2;
            offset2 = GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0);
          }
          state2 = GT_LOAD_FN(GenVfn_0045b3e4_2, GT_LOAD_P(GenVt_0045b3e4_ptr, entry->f_0)->f_18)(entry, 0x58);
          state = *handle6;
        }
        else
        {
          state2 = entry->f_75;
          state = *handle6;
        }
        if (state2 != state)
          goto label_2;
      }
      offset = 2;
      offset2 = 2;
      object3->f_0 = object4->f_0;
      object3->f_1 = *handle6;
      object3 = R8U_P(R8U_A((void *) object3) + 2);
      goto label_3;
    }
    label_2:
    if (word)
    {
      offset = 1;
      offset2 = 1;
      object3->f_0 = object4->f_0;
      object3 = (void *) (&object3->f_1);
      goto label_3;
    }

  }
  offset = 0;
  offset2 = 0;
  label_3:
  gen_callee_27bef3_00332018(object3, (s32) value2, value5);

  return gen_callee_50e2f2_fixac064f_00375a88(R8U_P(R8U_A((void *) object3) + value5), R8U_P(R8U_A(object4) + offset2), value6 - offset);
}
