/* GT PSP EBOOT 0x00462844 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_00462844(u32 value, GenObj_t31_arg1_34de2e *object2, GenObj_t31_arg2_cc5b40 *value3, s8 value4, s8 value5, u32 value6, u32 value7, u32 value8)
{
  GenFrame_00462844 frame;
  s8 state;
  s8 state2;
  void *handle;
  void *handle2;
  u8 *handle3;
  GenObj_t31_00462844_ptr2 *entry;
  u8 word;
  s32 offset;
  void *handle4;
  u32 *handle5;
  s32 offset2;
  u32 precision;
  GenObj_t31_00462844_ptr4 *entry2;
  GenObj_t31_00462844_tmp6 *entry3;
  u8 *handle6;
  u8 *handle7;
  (void) value6;
  frame.f_54 = (s32) value4;
  handle5 = (void *) (&value3->f_6c);
  GT_STORE_P(frame.f_5c , GT_LOAD_P(void, object2->f_0));
  frame.f_60 = (u32) object2->f_4;
  frame.f_58 = value;
  frame.f_50 = value7;
  frame.f_4c = value8;
  handle = gen_callee2_003582b0(gen_arrs32_00573484);
  frame.f_48 = 0;
  entry2 = (GenObj_t31_00462844_ptr4 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_t31_00462844_ptr4, value3->f_6c)->f_c + (R8U_A(handle) * 4)));
  entry3 = GT_LOAD_P(GenVt_00462844_ptr4, entry2->f_0);
  frame.f_44 = 0;
  if (entry3 == 0)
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
    gen_callee_004621c4(entry, handle5);
    gen_callee_003582f8(*handle5, entry, handle);
    entry3 = GT_LOAD_P(GenVt_00462844_ptr4, entry2->f_0);
  }
  handle = GT_LOAD_P(void, value3->f_4);
  if (((s32) R8U_A(handle)) < 0)
  {
    handle = R8U_P(6);
  }
  precision = R8U_A(handle);
  handle2 = R8U_P(R8U_A((void *) handle) + 0x138);
  if ((value3->f_c & 4) == 0)
  {
    handle2 = R8U_P(R8U_A((void *) handle) + 0x1e);
  }
  handle = R8U_P((R8U_A(__builtin_alloca((R8U_A(handle2) + 0x1eU) & 0xfffffff0)) - R8U_A(frame.f_17c)) + 4);
  gen_callee_003619b4(value3, frame.f_170, (s32) value5);
  frame.f_180 = gen_callee_00358230();
  frame.f_17c[0] = gen_callee_0046b354(R8U_A(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) handle) + ((s32) R8U_A(frame.f_17c))))) + (-4)), 0, R8U_A(frame.f_170), 0, value7, value8, R8U_A(&frame.f_180), precision);
  entry2 = gen_callee2_00360c80(handle5);
  handle2 = R8U_P((R8U_A(__builtin_alloca((frame.f_17c[0] + 0x1eU) & 0xfffffff0)) - R8U_A(frame.f_17c) - R8U_A(handle)) + 4);
  handle7 = (u8 *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) handle) + (((s32) R8U_A(frame.f_17c)) + R8U_A(handle2))))) + (-4)));
  handle6 = (u8 *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) handle) + (((s32) R8U_A(frame.f_17c)) + R8U_A(handle2))))) + (-4)));
  handle4 = R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) handle) + (((s32) R8U_A(frame.f_17c)) + frame.f_17c[0])))) + (-4));
  if (((s8) entry2->f_1c) == '\x01')
  {
    gen_callee4_00375a88(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) handle) + (((s32) R8U_A(frame.f_17c)) + R8U_A(handle2))))) + (-4)), R8U_P((((s32) R8U_A(frame.f_17c)) + R8U_A(handle)) + (-4)), R8U_A(handle4) - ((((s32) R8U_A(frame.f_17c)) + R8U_A(handle)) + (-4)));
    state2 = (s8) entry2->f_1c;
  }
  else
  {
    offset = 0;
    if (((s8) entry2->f_1c) == '\0')
    {
      handle3 = frame.f_160;
      do
      {
        *handle3 = (s8) offset;
        offset = offset + 1;
        handle3 = R8U_P(R8U_A(frame.f_160) + offset);
      }
      while (offset != 0x100);
      GT_LOAD_FN(GenVfn_00462844_2, GT_LOAD_P(GenVt_00462844_ptr4, entry2->f_0)->f_1c)(entry2, frame.f_160, &frame.f_60, ((s32) R8U_A(entry2)) + 0x1d);
      entry2->f_1c_u8 = 1;
      offset = gen_callee6_00332170(frame.f_160, ((s32) R8U_A(entry2)) + 0x1d, 0x100);
      if (offset != 0)
      {
        entry2->f_1c_u8 = 2;
        goto label_1;
      }
      (void) offset;
    }
    else
    {
      label_1:
      offset = R8U_A(GT_LOAD_P(GenVt_00462844_ptr4, entry2->f_0));

    }
    GT_LOAD_FN(GenVfn_00462844_2, GT_LOAD_P(GenVt_00462844_ptr4, entry2->f_0)->f_1c)(entry2, (((s32) R8U_A(frame.f_17c)) + R8U_A(handle)) + (-4), handle4, ((((s32) R8U_A(frame.f_17c)) + R8U_A(handle2)) + R8U_A(handle)) + (-4));
    state2 = (s8) entry2->f_1c;
  }
  handle4 = 0;
  if (state2 == '\0')
  {
    handle3 = frame.f_160;
    do
    {
      *handle3 = (s8) R8U_A(handle4);
      handle4 = R8U_P(R8U_A(handle4) + 1);
      handle3 = R8U_P(R8U_A(frame.f_160) + R8U_A(handle4));
    }
    while (R8U_A(handle4) != 0x100);
    GT_LOAD_FN(GenVfn_00462844_2, GT_LOAD_P(GenVt_00462844_ptr4, entry2->f_0)->f_1c)(entry2, frame.f_160, &frame.f_60, ((s32) R8U_A(entry2)) + 0x1d);
    entry2->f_1c_u8 = 1;
    handle4 = gen_callee7_00332170(frame.f_160, ((s32) R8U_A(entry2)) + 0x1d, 0x100);
    if (handle4 == 0)
    {
      state2 = GT_LOAD_FN(GenVfn_00462844_3, GT_LOAD_P(GenVt_00462844_ptr4, entry2->f_0)->f_18)(entry2, 0x2e);
    }
    else
    {
      entry2->f_1c_u8 = 2;
      state2 = GT_LOAD_FN(GenVfn_00462844_3, GT_LOAD_P(GenVt_00462844_ptr4, entry2->f_0)->f_18)(entry2, 0x2e);
    }
  }
  else
  {
    state2 = entry2->f_4b;
  }
  word = ((s8) entry3->f_24);
  handle3 = gen_callee_00375998(R8U_P(((((s32) R8U_A(frame.f_17c)) + R8U_A(handle2)) + R8U_A(handle)) + (-4)), (s32) state2, R8U_P(frame.f_17c[0]));
  if (handle3 != 0)
  {
    *handle3 = word;
  }
  if (entry3->f_10 == '\0')
  {
    handle = (void *) GT_LOAD_P(void, value3->f_8_ptr);
    label_2:
    if (frame.f_17c[0] < R8U_A(handle))
    {
      label_3:
      entry3 = R8U_P((R8U_A(__builtin_alloca((R8U_A(handle) + 0x1eU) & 0xfffffff0)) - R8U_A(handle6)));

      handle7 = R8U_P(R8U_A(handle6) + R8U_A(entry3));
      gen_callee_0045b858(frame.f_58, frame.f_54, handle, value3, R8U_P(R8U_A((void *) entry3) + ((s32) R8U_A(handle6))), handle6, frame.f_17c);
    }

  }
  else
  {
    if ((handle3 == 0) && (2 < frame.f_17c[0]))
    {
      state2 = *((s8 *) R8U_P(R8U_P((((s32) R8U_A(frame.f_17c)) + R8U_A(handle)) + (-3))));
      if (state2 < ':')
      {
        state = *((s8 *) R8U_P(R8U_P((((s32) R8U_A(frame.f_17c)) + R8U_A(handle)) + (-2))));
        if (state < ':')
        {
          if (state2 < '0')
          {
            handle = (void *) GT_LOAD_P(void, value3->f_8_ptr);
          }
          else
          {
            if ('/' < state)
              goto label_4;
            handle = (void *) GT_LOAD_P(void, value3->f_8_ptr);
          }
        }
        else
        {
          handle = (void *) GT_LOAD_P(void, value3->f_8_ptr);
        }
      }
      else
      {
        handle = (void *) GT_LOAD_P(void, value3->f_8_ptr);
      }
      goto label_2;
    }
    label_4:
    state2 = *((s8 *) R8U_P(R8U_P((((s32) R8U_A(frame.f_17c)) + R8U_A(handle)) + (-4))));

    handle4 = R8U_P((R8U_A(__builtin_alloca(((frame.f_17c[0] * 2) + 0x1eU) & 0xfffffff0)) - R8U_A(frame.f_17c) - R8U_A(handle2) - R8U_A(handle)) + 4);
    handle7 = (u8 *) R8U_P(R8U_P((((((s32) R8U_A(frame.f_17c)) + R8U_A(handle4)) + R8U_A(handle2)) + R8U_A(handle)) + (-4)));
    handle6 = (u8 *) R8U_P(R8U_P((((((s32) R8U_A(frame.f_17c)) + R8U_A(handle4)) + R8U_A(handle2)) + R8U_A(handle)) + (-4)));
    if (state2 == '-')
    {
      label_5:
      offset2 = 1;

      *((u8 *) R8U_P(R8U_P((((((s32) R8U_A(frame.f_17c)) + R8U_A(handle4)) + R8U_A(handle2)) + R8U_A(handle)) + (-4)))) = *((u8 *) R8U_P(R8U_P(((((s32) R8U_A(frame.f_17c)) + R8U_A(handle2)) + R8U_A(handle)) + (-4))));
      frame.f_17c[0] = frame.f_17c[0] + (-1);
      offset = 1;
    }
    else
    {
      offset2 = 0;
      offset = 0;
      if (state2 == '+')
        goto label_5;
    }
    gen_callee_004579a4(frame.f_58, entry3->f_8, entry3->f_c, (s32) entry3->f_25, handle3, R8U_P(((((((s32) R8U_A(frame.f_17c)) + offset) + R8U_A(handle4)) + R8U_A(handle2)) + R8U_A(handle)) + (-4)), gt_ptr_from_u32(R8U_P((((((s32) R8U_A(frame.f_17c)) + offset) + R8U_A(handle2)) + R8U_A(handle)) + (-4))), frame.f_17c);
    handle = (void *) GT_LOAD_P(void, value3->f_8_ptr);
    frame.f_17c[0] = offset2 + frame.f_17c[0];
    if (frame.f_17c[0] < R8U_A(handle))
      goto label_3;
  }
  handle = R8U_P(frame.f_17c[0]);
  value3->f_8 = 0;
  if (frame.f_60 == 0)
  {
    entry3 = R8U_P(GT_LOAD_FN(R8U_Fp, GT_LOAD_P(struct R8U_Vt, GT_LOAD_P(GenObj_t31_00462844_tmp6, frame.f_5c)->f_0)->f_30)(GT_LOAD_P(GenObj_t31_00462844_tmp6, frame.f_5c), handle7, frame.f_17c[0]));
    word = 1;
    if (R8U_A(handle) != R8U_A(entry3))
      goto label_6;
  }
  word = (u8) frame.f_60;
  label_6:
  frame.f_174 = (((u32) (((u32) ((((u32) frame.f_174) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word) & 255);

  return (((u64) frame.f_174) << 32) | ((u32) R8U_A(GT_LOAD_P(GenObj_t31_00462844_tmp6, frame.f_5c)));
}
